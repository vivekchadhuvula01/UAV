/*
 * PWM_Source.c
 *
 *  Created on: 21-May-2026
 *      Author: Vivek chadhuvula
 */

#include "PWM_Header.h"

struct PWM_Control_Counters PWM_Cntrl_Cntr;

struct PWM_Struct PWM_Settings;

void PWM_Settings_Init()
{
	/* @INFO: the pin stays HIGH as long as the counter is lower than the Capture/Compare Register (CCR)
	 * for 0% duty cycle CCR register should be 0 etc.
	 * */

	PWM_Settings.TIMx 			 	= TIM1;
	PWM_Settings.TIM_Presacler   	= 0; /* frequency = STIM1_CLK / (PSC + 1) * (ARR + 1)*/
	PWM_Settings.PWM_Duty_Cycle  	= 0; /* set this parameter to TIM ARR value for adjustable duty cycle*/

	/* These are duty cycle values for each channel High side MOSFET*/
	PWM_Settings.INH_A			 	= 0;
	PWM_Settings.INH_B			 	= 0;
	PWM_Settings.INH_C 			 	= 0;

	/* Low side MOSFET Duty cycle will be always zero */
	PWM_Settings.INL_A			 	= 0;
	PWM_Settings.INL_B			 	= 0;
	PWM_Settings.INL_C			 	= 0;
    /* this parameter is used to stop or start the PWMs*/
	PWM_Settings.Start_PWM 		 	= 0;

	PWM_Settings.Current_Phase 	 	= ESC_Step_0;
	PWM_Settings.Previous_Phase  	= ESC_Step_0;

	/* Initialize the PWM Control Counters*/
	PWM_Cntrl_Cntr.State     	 	= IDLE_STATE;
	PWM_Cntrl_Cntr.IDLE_State_Delay = 10;


	PWM_Settings.vPWM_Cntrs      	= &PWM_Cntrl_Cntr;

	 /* Init all parameters for PWM Channels */
	LL_TIM_SetAutoReload(PWM_Settings.TIMx, DUTY_CYCLE);
	LL_TIM_OC_SetCompareCH5(PWM_Settings.TIMx, HALF_DUTY_CYCLE); /* Trigger an internal interrupt exactly at 50% of the Duty cycle */
	LL_TIM_OC_SetDeadTime(PWM_Settings.TIMx, DEAD_TIME); /* set dead time */
	LL_TIM_EnableAllOutputs(PWM_Settings.TIMx); /*start all timers*/
	LL_TIM_EnableCounter(PWM_Settings.TIMx); /* Enable the counters*/

}


void PWM_Run(struct PWM_Struct *vPWM_Settings)
{
	if(vPWM_Settings->Start_PWM == 1)
	{
	 /* Set Output Channel with duty cycle from 0 to 7199*/
		 switch(vPWM_Settings->Current_Phase)
		 {
			 case ESC_Step_1:  /* A -> B  and C is disabled*/

				 /*Disable Capture Compare Register to  Disable PHASE C*/
				 LL_TIM_CC_DisableChannel(vPWM_Settings->TIMx, PHASE_C);

				 /* Phase A High side MOSFET needs to Turn ON*/
				 LL_TIM_OC_SetCompareCH1(vPWM_Settings->TIMx, vPWM_Settings->INH_A);

				 /* Phase A High side MOSFET needs to Turn ON*/
				 LL_TIM_OC_SetCompareCH2(vPWM_Settings->TIMx, vPWM_Settings->INL_B);
				 break;

			 case ESC_Step_2: /* A -> C and B is disabled*/
				 /* Repeat the above steps according to Power flow for remaining cases*/
				 LL_TIM_CC_DisableChannel(vPWM_Settings->TIMx, PHASE_B);

				 LL_TIM_OC_SetCompareCH1(vPWM_Settings->TIMx, vPWM_Settings->INH_A);

				 LL_TIM_OC_SetCompareCH3(vPWM_Settings->TIMx, vPWM_Settings->INL_C);
				 break;

			 case ESC_Step_3: /* B -> A and C is disabled*/
				 LL_TIM_CC_DisableChannel(vPWM_Settings->TIMx, PHASE_C);

				 LL_TIM_OC_SetCompareCH1(vPWM_Settings->TIMx, vPWM_Settings->INH_B);

				 LL_TIM_OC_SetCompareCH3(vPWM_Settings->TIMx, vPWM_Settings->INL_A);
				 break;

			 case ESC_Step_4: /* B -> C and Phase A is disabled*/
				 LL_TIM_CC_DisableChannel(vPWM_Settings->TIMx, PHASE_A);

				 LL_TIM_OC_SetCompareCH1(vPWM_Settings->TIMx, vPWM_Settings->INH_B);

				 LL_TIM_OC_SetCompareCH3(vPWM_Settings->TIMx, vPWM_Settings->INL_C);
				 break;

			 case ESC_Step_5: /* C -> A and Phase B is disabled*/
				 LL_TIM_CC_DisableChannel(vPWM_Settings->TIMx, PHASE_B);

				 LL_TIM_OC_SetCompareCH1(vPWM_Settings->TIMx, vPWM_Settings->INH_C);

				 LL_TIM_OC_SetCompareCH3(vPWM_Settings->TIMx, vPWM_Settings->INL_A);
				 break;

			 case ESC_Step_6: /* C -> B and Phase A is disabled*/
				 LL_TIM_CC_DisableChannel(vPWM_Settings->TIMx, PHASE_A);

				 LL_TIM_OC_SetCompareCH1(vPWM_Settings->TIMx, vPWM_Settings->INH_C);

				 LL_TIM_OC_SetCompareCH3(vPWM_Settings->TIMx, vPWM_Settings->INL_B);
				 break;

			 default: /* Default All PWMs are disabled */
				 LL_TIM_CC_DisableChannel(vPWM_Settings->TIMx, PHASE_A | PHASE_B | PHASE_C);

				 LL_TIM_OC_SetCompareCH1(vPWM_Settings->TIMx, vPWM_Settings->INL_C);

				 LL_TIM_OC_SetCompareCH3(vPWM_Settings->TIMx, vPWM_Settings->INL_B);
				 break;
		 }

	}

	else if(vPWM_Settings->Start_PWM == 0)
	{
		/*STOP all PWMs if start == 0*/
		 LL_TIM_CC_DisableChannel(vPWM_Settings->TIMx, PHASE_A | PHASE_B | PHASE_C);

		 LL_TIM_OC_SetCompareCH1(vPWM_Settings->TIMx, vPWM_Settings->INL_C);

		 LL_TIM_OC_SetCompareCH3(vPWM_Settings->TIMx, vPWM_Settings->INL_B);
	}

}


void Start_Motor(struct PWM_Struct *vPWM_Settings)
{
	/*check whether motor is in idle condition or not*/
	if((vPWM_Settings->vPWM_Cntrs->State == IDLE_STATE) && (vPWM_Settings->Start_PWM == 1))
	{
		HAL_ADC_Stop_DMA(&hadc1); /*stop adc dma in starting position*/
	}

}
