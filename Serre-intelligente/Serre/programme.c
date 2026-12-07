/* Etape 5 : regulation automatique (sans boutons)
 * arrosage si humidite < 40 % : 5 s de pompe puis 30 s de pause
 * ventilo si temperature > 28.0 degres, arret en dessous de 27.0
 * ligne 1 : mesures, ligne 2 : etat de la pompe (P) et du ventilo (V)
 */
#include <stdio.h>
#include "main.h"
#include "programme.h"
#include "lcd.h"
#include "capteurs.h"
#include "actionneurs.h"
#include "regulation.h"

#define PERIODE_MESURE_MS   500u
#define PUISSANCE_MARCHE    100u

#define SEUIL_HUMIDITE_PCT  40u
#define TEMP_MAX_DIXIEMES   280   // 28.0 degres

static capteurs_mesures_t mesures;
static uint8_t mesures_valides = 0;

static reglages_t reglages = { SEUIL_HUMIDITE_PCT, TEMP_MAX_DIXIEMES };

static uint8_t pompe_marche = 0;
static uint8_t ventilo_marche = 0;

static uint32_t instant_mesure = 0;


static void texte_temperature(char *texte, uint8_t taille, int16_t dixiemes)
{
    char signe = ' ';

    if (dixiemes < 0) {
        signe = '-';
        dixiemes = -dixiemes;
    }
    if (dixiemes > 999) {
        dixiemes = 999;
    }
    snprintf(texte, taille, "%c%2d.%d", signe, dixiemes / 10, dixiemes % 10);
}

// ligne 1 : "T: 23.5°C H: 45%"
static void texte_mesures(char *ligne, uint8_t taille)
{
    char temperature[8];

    if (mesures_valides == 0) {
        snprintf(ligne, taille, "Erreur capteurs");
        return;
    }
    texte_temperature(temperature, sizeof temperature, mesures.temp_dixiemes);
    snprintf(ligne, taille, "T:%.5s\xDF" "C H:%3u%%", temperature, mesures.humidite_pct % 1000u);
}

static const char *texte_etat(uint8_t marche)
{
    if (marche == 1) {
        return "ON";
    }
    return "OFF";
}

static void appliquer_actionneurs(void)
{
    if (pompe_marche == 1) {
        actionneur_regler(ACT_POMPE, PUISSANCE_MARCHE);
    } else {
        actionneur_regler(ACT_POMPE, 0);
    }

    if (ventilo_marche == 1) {
        actionneur_regler(ACT_VENTILO, PUISSANCE_MARCHE);
    } else {
        actionneur_regler(ACT_VENTILO, 0);
    }
}

static void afficher(void)
{
    char ligne1[LCD_COLS + 1];
    char ligne2[LCD_COLS + 1];

    texte_mesures(ligne1, sizeof ligne1);
    snprintf(ligne2, sizeof ligne2, "AUTO P:%-3s V:%-3s", texte_etat(pompe_marche), texte_etat(ventilo_marche));

    lcd_print_line(0, ligne1);
    lcd_print_line(1, ligne2);
}

static void decider_actionneurs(uint32_t maintenant)
{
    commandes_t commandes;

    if (mesures_valides == 1) {
        regulation_maj(&mesures, &reglages, maintenant, &commandes);
        pompe_marche = commandes.pompe;
        ventilo_marche = commandes.ventilo;
    } else {
        // si les capteurs ne marchent pas on arrete tout
        pompe_marche = 0;
        ventilo_marche = 0;
    }
    appliquer_actionneurs();
}


void programme_init(void)
{
    lcd_init();
    actionneurs_init();
    regulation_init();
    lcd_print_line(0, "Etape 5");
    lcd_print_line(1, "Regulation auto");

    if (capteurs_init() != 0) {
        lcd_print_line(1, "Erreur ADC");
        while (1) {
        }
    }
    HAL_Delay(1000);

    instant_mesure = HAL_GetTick();
}

void programme_boucle(void)
{
    uint32_t maintenant = HAL_GetTick();

    // mesure, regulation et affichage toutes les 500 ms
    if (maintenant - instant_mesure >= PERIODE_MESURE_MS) {
        instant_mesure = maintenant;
        if (capteurs_lire(&mesures) == 0) {
            mesures_valides = 1;
        } else {
            mesures_valides = 0;
        }
        decider_actionneurs(maintenant);
        afficher();
        HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);
    }
}
