/* actionneurs.c - PWM avec TIM1 (pompe) et TIM3 (ventilo)
 * compteur a 1 MHz, ARR = 999 -> periode de 1 ms
 * la sortie est a 1 tant que le compteur < CCR
 */
#include "actionneurs.h"
#include "main.h"

#define PWM_CPT_HZ  1000000u
#define PWM_ARR     (PWM_CPT_HZ / PWM_FREQ_HZ - 1u)   // 999

static uint8_t puissance[ACT_NOMBRE];


static void demarrer_timer(TIM_TypeDef *tim)
{
    tim->PSC = SystemCoreClock / PWM_CPT_HZ - 1u;   // 16 MHz / 16 = 1 MHz
    tim->ARR = PWM_ARR;
    tim->EGR = TIM_EGR_UG;                          // charge PSC et ARR
    tim->CR1 |= TIM_CR1_CEN;                        // demarre le compteur
}


void actionneurs_init(void)
{
    TIM1->CCR1 = 0u;
    TIM3->CCR3 = 0u;

    demarrer_timer(TIM1);
    demarrer_timer(TIM3);

    TIM1->CCER |= TIM_CCER_CC1E;
    TIM1->BDTR |= TIM_BDTR_MOE;   // TIM1 est un timer avance, il faut aussi mettre MOE
    TIM3->CCER |= TIM_CCER_CC3E;

    puissance[ACT_POMPE] = 0u;
    puissance[ACT_VENTILO] = 0u;
}

int8_t actionneur_regler(actionneur_t act, uint8_t pourcent)
{
    uint32_t ccr;

    if (act >= ACT_NOMBRE) {
        return -1;
    }
    if (pourcent > 100u) {
        pourcent = 100u;
    }
    puissance[act] = pourcent;

    ccr = ((uint32_t)pourcent * (PWM_ARR + 1u)) / 100u;
    if (act == ACT_POMPE) {
        TIM1->CCR1 = ccr;
    } else {
        TIM3->CCR3 = ccr;
    }
    return 0;
}

uint8_t actionneur_lire(actionneur_t act)
{
    if (act >= ACT_NOMBRE) {
        return 0u;
    }
    return puissance[act];
}
