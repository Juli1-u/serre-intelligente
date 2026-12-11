/* Etape 8 (bonus) : test de la photoresistance (pont diviseur sur A2) et de la LED d'eclairage
 * ligne 1 : temperature et humidite (comme avant)
 * ligne 2 : luminosite en % et valeur brute (B) pour la calibration
 * la LED s'allume quand la luminosite passe sous 30 %
 * la pompe et le ventilo restent arretes
 */
#include <stdio.h>
#include "main.h"
#include "programme.h"
#include "lcd.h"
#include "capteurs.h"
#include "actionneurs.h"
#include "lumiere.h"

#define PERIODE_MESURE_MS  500u
#define SEUIL_LUMIERE      30   // %

static capteurs_mesures_t mesures;
static uint8_t mesures_valides = 0;

static uint8_t lumiere_pct = 0;
static uint16_t lumiere_brut = 0;
static uint8_t lumiere_valide = 0;

static uint32_t instant_mesure = 0;


// transforme 235 en " 23.5"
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

static void afficher(void)
{
    char ligne1[LCD_COLS + 1];
    char ligne2[LCD_COLS + 1];
    char temperature[8];

    if (mesures_valides == 1) {
        texte_temperature(temperature, sizeof temperature, mesures.temp_dixiemes);
        snprintf(ligne1, sizeof ligne1, "T:%.5s\xDF" "C H:%3u%%", temperature, mesures.humidite_pct % 1000u);
    } else {
        snprintf(ligne1, sizeof ligne1, "Erreur capteurs");
    }

    if (lumiere_valide == 1) {
        snprintf(ligne2, sizeof ligne2, "Lum:%3u%% B:%4u", lumiere_pct % 1000u, lumiere_brut % 10000u);
    } else {
        snprintf(ligne2, sizeof ligne2, "Erreur lumiere");
    }

    lcd_print_line(0, ligne1);
    lcd_print_line(1, ligne2);
}


void programme_init(void)
{
    lcd_init();
    actionneurs_init();   // pompe et ventilo a 0 %
    lcd_print_line(0, "Etape 8");
    lcd_print_line(1, "Luminosite");

    if (capteurs_init() != 0) {
        lcd_print_line(1, "Erreur ADC");
        while (1) {
        }
    }
    lumiere_init();
    HAL_Delay(1000);

    instant_mesure = HAL_GetTick();
}

void programme_boucle(void)
{
    uint32_t maintenant = HAL_GetTick();

    if (maintenant - instant_mesure >= PERIODE_MESURE_MS) {
        instant_mesure = maintenant;

        if (capteurs_lire(&mesures) == 0) {
            mesures_valides = 1;
        } else {
            mesures_valides = 0;
        }

        if (lumiere_lire(&lumiere_pct, &lumiere_brut) == 0) {
            lumiere_valide = 1;
        } else {
            lumiere_valide = 0;
        }

        // LED allumee s'il fait sombre
        if (lumiere_valide == 1 && lumiere_pct < SEUIL_LUMIERE) {
            eclairage_regler(1);
        } else {
            eclairage_regler(0);
        }

        afficher();
        HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);
    }
}
