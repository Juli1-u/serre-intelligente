/* capteurs.h - TMP235 sur A0 et capteur d'humidite Grove sur A1 */

#ifndef CAPTEURS_H
#define CAPTEURS_H

#include <stdint.h>

// calibration du capteur d'humidite (valeur brute ADC)
// la tension baisse quand c'est mouille
// a remplacer par nos mesures : capteur a l'air et capteur dans l'eau
#define HUM_BRUT_SEC      3100u
#define HUM_BRUT_MOUILLE  1500u

typedef struct {
    int16_t  temp_dixiemes;     // ex : 234 = 23,4 degres
    uint16_t temp_millivolts;   // tension du TMP235
    uint8_t  humidite_pct;      // 0 a 100 %
    uint16_t humidite_brut;     // valeur brute pour la calibration
} capteurs_mesures_t;

int8_t capteurs_init(void);
int8_t capteurs_lire(capteurs_mesures_t *mesures);

#endif
