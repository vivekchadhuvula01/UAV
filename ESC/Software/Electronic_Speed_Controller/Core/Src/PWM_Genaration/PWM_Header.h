/*
 * PWM_Header.h
 *
 *  Created on: 21-May-2026
 *      Author: Vivek chadhuvula
 */

#ifndef SRC_PWM_GENARATION_PWM_HEADER_H_
#define SRC_PWM_GENARATION_PWM_HEADER_H_

#include "main.h"

/*
 * 3-phase ESC using 6x PWM mode on the DRV8353,
 * use three timer channels to control all 6 pins :

Phase A: TIM1_CH1 -> INHA | TIM1_CH1N -> INLA

Phase B: TIM1_CH2 -> INHB | TIM1_CH2N -> INLB

Phase C: TIM1_CH3 -> INHC | TIM1_CH3N -> INLC

@INFO: DUTY CYCLE can be adjusted from 0 to 7199 for 0% to 100% respectively
 * */

#define PHASE_A ( LL_TIM_CHANNEL_CH1 | LL_TIM_CHANNEL_CH1N )
#define PHASE_B ( LL_TIM_CHANNEL_CH2 | LL_TIM_CHANNEL_CH2N )
#define PHASE_C ( LL_TIM_CHANNEL_CH3 | LL_TIM_CHANNEL_CH3N )

typedef enum {
	ESC_State_0,  /* All States are off*/
	ESC_State_1,  /* A -> B */
	ESC_State_2,  /* A -> C */
	ESC_State_3,  /* B -> C */
	ESC_State_4,  /* B -> A */
	ESC_State_5,  /* C -> A */
	ESC_State_6,  /* C -> B */
}ESC_State_t;

struct PWM_Struct{
	TIM_TypeDef TIMx;
	volatile uint32_t TIM_Presacler;
	volatile uint16_t PWM_Duty_Cycle;

	volatile uint16_t INH_A;
	volatile uint16_t INH_B;
	volatile uint16_t INH_C;

	volatile uint16_t INL_A;
	volatile uint16_t INL_B;
	volatile uint16_t INL_C;

	volatile ESC_State_t Current_Phase;
	volatile ESC_State_t Previous_Phase;

	volatile uint8_t Start_PWM;

	volatile uint16_t Phase_A_Back_EMF;
	volatile uint16_t Phase_B_Back_EMF;
	volatile uint16_t Phase_C_Back_EMF;
};

extern struct PWM_Struct PWM_Settings;

void PWM_Settings_Init();

void PWM_Run(struct PWM_Struct *vPWM_Settings);


#endif /* SRC_PWM_GENARATION_PWM_HEADER_H_ */
