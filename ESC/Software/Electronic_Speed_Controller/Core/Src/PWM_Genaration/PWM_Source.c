/*
 * PWM_Source.c
 *
 *  Created on: 21-May-2026
 *      Author: Vivek chadhuvula
 */

#include "PWM_Header.h"

void PWM_Settings_Init()
{
	/* @INFO: the pin stays HIGH as long as the counter is lower than the Capture/Compare Register (CCR)
	 * for 0% duty cycle CCR register should be 0 etc.
	 * */

	PWM_Settings.TIMx 			 = TIM1;
	PWM_Settings.TIM_Presacler   = 0; /* frequency = STIM1_CLK / (PSC + 1) * (ARR + 1)*/
	PWM_Settings.PWM_Duty_Cycle  = 0; /* set this parameter to TIM ARR value for adjustable duty cycle*/

	/* These are CCR values for each channel*/
	PWM_Settings.INH_A			 = 0;
	PWM_Settings.INH_B			 = 0;
	PWM_Settings.INH_C 			 = 0;
	PWM_Settings.INL_A			 = 0;
	PWM_Settings.INL_B			 = 0;
	PWM_Settings.INL_C			 = 0;
	PWM_Settings.Start_PWM 		 = 1;

	PWM_Settings.Current_Phase 	 = ESC_State_0;
	PWM_Settings.Previous_Phase  = ESC_State_0;
	 /*
	  * Init all parameters for PWM Channels
	  * */
	LL_TIM_OC_SetDeadTime(TIM1, 100);
	LL_TIM_EnableAllOutputs(TIM1); /*start all timers*/
	LL_TIM_EnableCounter(TIM1); /* Enable the counters*/

}


