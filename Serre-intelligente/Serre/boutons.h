/* boutons.h - les 4 boutons (entre la broche et GND, pull-up interne)
 * MODE = D2 (PA15)   PLUS = D3 (PB1)   MOINS = D4 (PA10)   OK = D5 (PA9)
 */
#ifndef BOUTONS_H
#define BOUTONS_H

#include <stdint.h>

#define BOUTONS_PERIODE_MS  10u   // boutons_scruter() a appeler toutes les 10 ms
#define BOUTONS_STABLE      3u    // 3 lectures pareilles = appui valide (anti-rebond)

typedef enum {
    BTN_MODE = 0,
    BTN_PLUS,
    BTN_MOINS,
    BTN_OK,
    BTN_NOMBRE
} bouton_t;

void boutons_scruter(void);
uint8_t bouton_appui(bouton_t b);   // renvoie 1 une seule fois par appui

#endif
