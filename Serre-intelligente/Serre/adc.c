/* adc.c - ADC1 en acces registres (RM0444 chapitre ADC) */

#include "adc.h"
#include "main.h"

#define ADC_TIMEOUT   100000u   // pour ne pas rester bloque dans une boucle d'attente
#define ADC_CH_MAX    18u


// attend qu'un bit du registre ISR passe a 1, renvoie -1 si trop long
static int8_t wait_flag(uint32_t flag)
{
    uint32_t n = ADC_TIMEOUT;
    while ((ADC1->ISR & flag) == 0u) {
        n--;
        if (n == 0u) {
            return -1;
        }
    }
    return 0;
}

static void short_wait(uint32_t loops)
{
    volatile uint32_t n = loops;
    while (n--) { }
}


int8_t adc_init(void)
{
    uint32_t n;

    if ((ADC1->CR & ADC_CR_ADEN) != 0u) {
        return 0;   // deja allume
    }

    // regulateur interne de l'ADC (normalement deja active par CubeMX)
    if ((ADC1->CR & ADC_CR_ADVREGEN) == 0u) {
        ADC1->CR |= ADC_CR_ADVREGEN;
        short_wait(2000u);
    }

    // calibration
    ADC1->CR |= ADC_CR_ADCAL;
    n = ADC_TIMEOUT;
    while ((ADC1->CR & ADC_CR_ADCAL) != 0u) {
        n--;
        if (n == 0u) {
            return -1;
        }
    }
    short_wait(200u);   // il faut attendre un peu apres la calibration sinon ADEN ne marche pas

    // CubeMX met CHSELRMOD a 1, on le remet a 0 : un bit par canal dans CHSELR
    ADC1->CFGR1 &= ~ADC_CFGR1_CHSELRMOD;

    // temps d'echantillonnage max (160,5 cycles) pour une mesure plus stable
    ADC1->SMPR = (ADC1->SMPR & ~ADC_SMPR_SMP1) | (7u << ADC_SMPR_SMP1_Pos);

    // allumage de l'ADC, on attend ADRDY
    ADC1->ISR = ADC_ISR_ADRDY;
    n = ADC_TIMEOUT;
    while ((ADC1->ISR & ADC_ISR_ADRDY) == 0u) {
        if ((ADC1->CR & ADC_CR_ADEN) == 0u) {
            ADC1->CR |= ADC_CR_ADEN;
        }
        n--;
        if (n == 0u) {
            return -1;
        }
    }
    return 0;
}

int8_t adc_read(uint8_t channel, uint16_t *value)
{
    if (channel > ADC_CH_MAX || value == 0) {
        return -1;
    }

    // choix du canal (2 formats possibles selon CHSELRMOD)
    ADC1->ISR = ADC_ISR_CCRDY;
    if ((ADC1->CFGR1 & ADC_CFGR1_CHSELRMOD) != 0u) {
        ADC1->CHSELR = 0xFFFFFFF0uL | channel;
    } else {
        ADC1->CHSELR = (1uL << channel);
    }
    if (wait_flag(ADC_ISR_CCRDY) != 0) {
        return -1;
    }

    // on lance la conversion et on attend la fin (EOC)
    ADC1->CR |= ADC_CR_ADSTART;
    if (wait_flag(ADC_ISR_EOC) != 0) {
        return -1;
    }
    *value = (uint16_t)ADC1->DR;
    return 0;
}

// moyenne de plusieurs mesures pour enlever le bruit
int8_t adc_read_average(uint8_t channel, uint8_t count, uint16_t *value)
{
    uint32_t somme = 0;
    uint16_t v;

    if (count == 0u || count > 64u || value == 0) {
        return -1;
    }
    for (uint8_t i = 0; i < count; i++) {
        if (adc_read(channel, &v) != 0) {
            return -1;
        }
        somme += v;
    }
    *value = (uint16_t)(somme / count);
    return 0;
}

uint16_t adc_to_millivolts(uint16_t raw)
{
    return (uint16_t)(((uint32_t)raw * ADC_VREF_MV) / ADC_MAX);
}
