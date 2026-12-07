/* boutons.c - lecture des boutons avec anti-rebond */

#include "boutons.h"
#include "main.h"

static GPIO_TypeDef * const port[BTN_NOMBRE] = {
    BTN_MODE_GPIO_Port, BTN_PLUS_GPIO_Port, BTN_MOINS_GPIO_Port, BTN_OK_GPIO_Port
};
static const uint16_t pin[BTN_NOMBRE] = {
    BTN_MODE_Pin, BTN_PLUS_Pin, BTN_MOINS_Pin, BTN_OK_Pin
};

static uint8_t etat_stable[BTN_NOMBRE];      // 1 = appuye
static uint8_t compteur[BTN_NOMBRE];         // nb de lectures differentes de l'etat stable
static volatile uint8_t appui[BTN_NOMBRE];   // appui pas encore lu


// 1 si le bouton est appuye (la broche est a 0 a cause du pull-up)
static uint8_t lire_brut(uint8_t i)
{
    if ((port[i]->IDR & pin[i]) == 0u) {
        return 1u;
    }
    return 0u;
}


void boutons_scruter(void)
{
    for (uint8_t i = 0; i < BTN_NOMBRE; i++) {
        uint8_t brut = lire_brut(i);

        if (brut == etat_stable[i]) {
            compteur[i] = 0u;
        } else {
            compteur[i]++;
            // le changement est pris en compte seulement s'il dure (rebonds)
            if (compteur[i] >= BOUTONS_STABLE) {
                etat_stable[i] = brut;
                compteur[i] = 0u;
                if (brut == 1u) {
                    appui[i] = 1u;
                }
            }
        }
    }
}

uint8_t bouton_appui(bouton_t b)
{
    if (b >= BTN_NOMBRE || appui[b] == 0u) {
        return 0u;
    }
    appui[b] = 0u;
    return 1u;
}
