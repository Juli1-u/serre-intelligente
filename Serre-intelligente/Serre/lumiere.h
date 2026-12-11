/* lumiere.h - bonus : capteur de luminosite et eclairage
 * photoresistance en pont diviseur avec une resistance fixe de 10 kohms :
 *   3V3 -> photoresistance -> A2 (PA4, canal ADC 4) -> 10 kohms -> GND
 *   Vout = 3,3 * 10k / (10k + R_photo)
 *   plus il y a de lumiere, plus R_photo baisse, donc plus la tension sur A2 monte
 * LED d'eclairage : A3 (PA5) -> resistance 330 ohms -> LED -> GND
 * PA4 et PA5 ne sont pas dans le .ioc, on les regle ici avec les registres
 */
#ifndef LUMIERE_H
#define LUMIERE_H

#include <stdint.h>

#define LUM_CANAL_ADC   4u   // PA4 = ADC1_IN4

// calibration (valeur brute ADC), a remplacer par nos mesures :
// photoresistance cachee avec le doigt -> LUM_BRUT_NOIR, lampe du telephone dessus -> LUM_BRUT_PLEIN
#define LUM_BRUT_NOIR   1700u
#define LUM_BRUT_PLEIN  3800u

void lumiere_init(void);
int8_t lumiere_lire(uint8_t *pourcent, uint16_t *brut);   // 0 % = noir, 100 % = pleine lumiere
void eclairage_regler(uint8_t marche);                    // 1 = LED allumee

#endif
