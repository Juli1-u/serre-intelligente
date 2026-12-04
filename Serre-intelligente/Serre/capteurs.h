/* capteurs.h - TMP235 sur A0 (l'humidite sera ajoutee a l'etape 3) */

#ifndef CAPTEURS_H
#define CAPTEURS_H

#include <stdint.h>

typedef struct {
    int16_t  temp_dixiemes;     // ex : 234 = 23,4 degres
    uint16_t temp_millivolts;   // tension du TMP235
} capteurs_mesures_t;

int8_t capteurs_init(void);
int8_t capteurs_lire(capteurs_mesures_t *mesures);

#endif
