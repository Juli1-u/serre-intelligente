/* regulation.c
 * arrosage : 3 etats  REPOS -> ARROSAGE -> PAUSE -> REPOS
 * ventilo  : marche au dessus du seuil, arret en dessous de seuil - 1 degre
 */
#include "regulation.h"

typedef enum {
    ARROSAGE_REPOS = 0,
    ARROSAGE_EN_COURS,
    ARROSAGE_PAUSE
} etat_arrosage_t;

static etat_arrosage_t etat_arrosage;
static uint32_t debut_etat_ms;
static uint8_t ventilo_marche;


void regulation_init(void)
{
    etat_arrosage = ARROSAGE_REPOS;
    debut_etat_ms = 0u;
    ventilo_marche = 0u;
}

void regulation_maj(const capteurs_mesures_t *m, const reglages_t *r,
                    uint32_t maintenant_ms, commandes_t *cmd)
{
    uint32_t ecoule = maintenant_ms - debut_etat_ms;

    // arrosage
    switch (etat_arrosage) {
    case ARROSAGE_REPOS:
        if (m->humidite_pct < r->seuil_humidite) {
            etat_arrosage = ARROSAGE_EN_COURS;
            debut_etat_ms = maintenant_ms;
        }
        break;
    case ARROSAGE_EN_COURS:
        if (ecoule >= ARROSAGE_DUREE_MS) {
            etat_arrosage = ARROSAGE_PAUSE;
            debut_etat_ms = maintenant_ms;
        }
        break;
    case ARROSAGE_PAUSE:
    default:
        // on attend que l'eau descende dans la terre avant de remesurer
        if (ecoule >= ARROSAGE_PAUSE_MS) {
            etat_arrosage = ARROSAGE_REPOS;
        }
        break;
    }

    if (etat_arrosage == ARROSAGE_EN_COURS) {
        cmd->pompe = 1u;
    } else {
        cmd->pompe = 0u;
    }

    // ventilation avec hysteresis
    if (m->temp_dixiemes > r->temp_max_dixiemes) {
        ventilo_marche = 1u;
    } else if (m->temp_dixiemes <= r->temp_max_dixiemes - VENTILO_HYST) {
        ventilo_marche = 0u;
    }
    cmd->ventilo = ventilo_marche;
}
