/* Etape 6 : test des 4 boutons
 * ecran principal : mesures + nom du dernier bouton appuye et nombre d'appuis
 * OK change d'ecran (principal <-> calibration humidite)
 * la pompe et le ventilo restent arretes pendant ce test
 *
 * les boutons sont lus toutes les 10 ms avec HAL_GetTick()
 * (un HAL_Delay de 500 ms ferait rater des appuis)
 */
#include <stdio.h>
#include "main.h"
#include "programme.h"
#include "lcd.h"
#include "capteurs.h"
#include "boutons.h"
#include "actionneurs.h"

#define PERIODE_BOUTONS_MS  10u
#define PERIODE_MESURE_MS   500u

#define ECRAN_PRINCIPAL     0u
#define ECRAN_CALIBRATION   1u

static capteurs_mesures_t mesures;
static uint8_t mesures_valides = 0;
static uint8_t ecran = ECRAN_PRINCIPAL;

static const char *dernier_bouton = "-----";
static uint16_t nombre_appuis = 0;

static uint32_t instant_boutons = 0;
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

static void afficher(void)
{
    char ligne1[LCD_COLS + 1];
    char ligne2[LCD_COLS + 1];

    if (ecran == ECRAN_PRINCIPAL) {
        texte_mesures(ligne1, sizeof ligne1);
        snprintf(ligne2, sizeof ligne2, "%-5.5s appuis:%3u", dernier_bouton, nombre_appuis % 1000u);
    } else {
        snprintf(ligne1, sizeof ligne1, "Calib. humidite");
        snprintf(ligne2, sizeof ligne2, "Brut: %4u", mesures.humidite_brut % 10000u);
    }
    lcd_print_line(0, ligne1);
    lcd_print_line(1, ligne2);
}

static void noter_appui(const char *nom_bouton)
{
    dernier_bouton = nom_bouton;
    nombre_appuis++;
}

// renvoie 1 s'il faut mettre a jour l'ecran
static uint8_t gerer_boutons(void)
{
    uint8_t a_rafraichir = 0;

    if (bouton_appui(BTN_MODE)) {
        noter_appui("MODE");
        a_rafraichir = 1;
    }
    if (bouton_appui(BTN_PLUS)) {
        noter_appui("PLUS");
        a_rafraichir = 1;
    }
    if (bouton_appui(BTN_MOINS)) {
        noter_appui("MOINS");
        a_rafraichir = 1;
    }
    if (bouton_appui(BTN_OK)) {
        noter_appui("OK");
        if (ecran == ECRAN_PRINCIPAL) {
            ecran = ECRAN_CALIBRATION;
        } else {
            ecran = ECRAN_PRINCIPAL;
        }
        a_rafraichir = 1;
    }
    return a_rafraichir;
}


void programme_init(void)
{
    lcd_init();
    actionneurs_init();   // pompe et ventilo a 0 %
    lcd_print_line(0, "Etape 6");
    lcd_print_line(1, "Boutons");

    if (capteurs_init() != 0) {
        lcd_print_line(1, "Erreur ADC");
        while (1) {
        }
    }
    HAL_Delay(1000);

    instant_boutons = HAL_GetTick();
    instant_mesure = HAL_GetTick();
}

void programme_boucle(void)
{
    uint32_t maintenant = HAL_GetTick();   // temps en ms depuis le demarrage

    // boutons toutes les 10 ms
    if (maintenant - instant_boutons >= PERIODE_BOUTONS_MS) {
        instant_boutons = maintenant;
        boutons_scruter();
        if (gerer_boutons() == 1) {
            afficher();
        }
    }

    // mesures toutes les 500 ms
    if (maintenant - instant_mesure >= PERIODE_MESURE_MS) {
        instant_mesure = maintenant;
        if (capteurs_lire(&mesures) == 0) {
            mesures_valides = 1;
        } else {
            mesures_valides = 0;
        }
        afficher();
        HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);
    }
}
