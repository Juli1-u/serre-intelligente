/* adc.h - lecture de l'ADC1 canal par canal (registres) */

#ifndef ADC_H
#define ADC_H

#include <stdint.h>

#define ADC_VREF_MV   3300u   // tension de reference (3,3 V)
#define ADC_MAX       4095u   // ADC 12 bits
#define ADC_CH_TEMP   0u      // A0 (PA0) : TMP235
#define ADC_CH_HUM    1u      // A1 (PA1) : capteur d'humidite

int8_t adc_init(void);
int8_t adc_read(uint8_t channel, uint16_t *value);
int8_t adc_read_average(uint8_t channel, uint8_t count, uint16_t *value);
uint16_t adc_to_millivolts(uint16_t raw);

#endif
