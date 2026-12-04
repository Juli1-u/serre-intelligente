/* Etape 1 : test de l'ecran LCD
 * ligne 1 : titre, ligne 2 : compteur qui augmente toutes les secondes
 */
#include <stdio.h>
#include "main.h"
#include "programme.h"
#include "lcd.h"

#define PERIODE_COMPTEUR_MS  1000u

static uint16_t compteur_secondes = 0;


void programme_init(void)
{
    lcd_init();
    lcd_print_line(0, "Etape 1 : LCD");
    lcd_print_line(1, "Demarrage...");
    HAL_Delay(1000);
}

void programme_boucle(void)
{
    char ligne[LCD_COLS + 1];   // 16 caracteres + '\0'

    snprintf(ligne, sizeof ligne, "Compteur: %5u", compteur_secondes);
    lcd_print_line(1, ligne);

    HAL_GPIO_TogglePin(LD3_GPIO_Port, LD3_Pin);   // LED pour voir que le programme tourne

    compteur_secondes++;
    HAL_Delay(PERIODE_COMPTEUR_MS);
}
