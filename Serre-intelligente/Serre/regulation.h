/* regulation.h - arrosage et ventilation automatiques */

#ifndef REGULATION_H
#define REGULATION_H

#include <stdint.h>
#include "capteurs.h"

#define ARROSAGE_DUREE_MS   5000u    // la pompe tourne 5 s
#define ARROSAGE_PAUSE_MS   30000u   // puis on attend 30 s
#define VENTILO_HYST        10       // hysteresis de 1,0 degre (en dixiemes)

typedef struct {
    uint8_t seuil_humidite;      // arrosage si humidite < seuil (%)
    int16_t temp_max_dixiemes;   // ventilo si temperature > temp_max
} reglages_t;

typedef struct {
    uint8_t pompe;     // 1 = marche
    uint8_t ventilo;   // 1 = marche
} commandes_t;

void regulation_init(void);
void regulation_maj(const capteurs_mesures_t *m, const reglages_t *r,
                    uint32_t maintenant_ms, commandes_t *cmd);

#endif
