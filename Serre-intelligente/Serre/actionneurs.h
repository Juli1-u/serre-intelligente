/* actionneurs.h - pompe et ventilateur en PWM via le MotoDriver2
 * pompe = D9 (PA8, TIM1 CH1) -> IN1      ventilo = D6 (PB0, TIM3 CH3) -> IN3
 * IN2 et IN4 a GND
 */
#ifndef ACTIONNEURS_H
#define ACTIONNEURS_H

#include <stdint.h>

#define PWM_FREQ_HZ   1000u   // PWM a 1 kHz

typedef enum {
    ACT_POMPE = 0,
    ACT_VENTILO,
    ACT_NOMBRE
} actionneur_t;

void actionneurs_init(void);
int8_t actionneur_regler(actionneur_t act, uint8_t pourcent);   // 0 a 100 %
uint8_t actionneur_lire(actionneur_t act);

#endif
