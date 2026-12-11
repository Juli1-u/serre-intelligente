/* lumiere.c - lecture du capteur de luminosite et commande de la LED */

#include "lumiere.h"
#include "adc.h"
#include "main.h"

#define LED_PIN   5u   // PA5


void lumiere_init(void)
{
    // PA4 : mode analogique (MODER = 11), c'est deja le cas au reset mais on le met quand meme
    GPIOA->MODER |= (3u << (4u * 2u));

    // PA5 : sortie (MODER = 01), push-pull, LED eteinte au depart
    GPIOA->MODER &= ~(3u << (LED_PIN * 2u));
    GPIOA->MODER |= (1u << (LED_PIN * 2u));
    GPIOA->OTYPER &= ~(1u << LED_PIN);
    eclairage_regler(0);
}

int8_t lumiere_lire(uint8_t *pourcent, uint16_t *brut)
{
    int32_t p;

    if (adc_read_average(LUM_CANAL_ADC, 16u, brut) != 0) {
        return -1;
    }

    // regle de trois entre noir (0 %) et plein (100 %)
    // marche aussi si on inverse le pont (photoresistance cote GND), la tension baisse alors avec la lumiere
    p = ((int32_t)*brut - (int32_t)LUM_BRUT_NOIR) * 100 / ((int32_t)LUM_BRUT_PLEIN - (int32_t)LUM_BRUT_NOIR);
    if (p < 0) {
        p = 0;
    }
    if (p > 100) {
        p = 100;
    }
    *pourcent = (uint8_t)p;
    return 0;
}

void eclairage_regler(uint8_t marche)
{
    if (marche) {
        GPIOA->BSRR = (1u << LED_PIN);
    } else {
        GPIOA->BSRR = (1u << (LED_PIN + 16u));
    }
}
