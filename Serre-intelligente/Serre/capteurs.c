/* capteurs.c - conversion de la valeur de l'ADC en degres */

#include "capteurs.h"
#include "adc.h"

#define NB_MESURES   16u   // nombre de mesures pour la moyenne


// TMP235 : 500 mV a 0 degre puis 10 mV par degre
// donc temperature en dixiemes = mV - 500
static int16_t tmp235_dixiemes(uint16_t millivolts)
{
    return (int16_t)((int32_t)millivolts - 500);
}


int8_t capteurs_init(void)
{
    return adc_init();
}

int8_t capteurs_lire(capteurs_mesures_t *mesures)
{
    uint16_t brut_temp;

    if (mesures == 0) {
        return -1;
    }
    if (adc_read_average(ADC_CH_TEMP, NB_MESURES, &brut_temp) != 0) {
        return -1;
    }

    mesures->temp_millivolts = adc_to_millivolts(brut_temp);
    mesures->temp_dixiemes = tmp235_dixiemes(mesures->temp_millivolts);
    return 0;
}
