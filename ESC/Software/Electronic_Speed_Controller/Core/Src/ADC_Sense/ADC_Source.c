/*
 * ADC_Source.c
 *
 *  Created on: 23-May-2026
 *      Author: Vivek chadhuvula
 */

#include "ADC_Header.h"


struct ADC_Control ADC_Ctrl;

void ADC_Init()
{
	/*Initialize ADC_Ctrl variables*/
	ADC_Ctrl.ADC_PHASE_A 	 = 0;
	ADC_Ctrl.ADC_PHASE_B 	 = 0;
	ADC_Ctrl.ADC_PHASE_C 	 = 0;

	/*start calibration for internal ADC*/
	/*wait till calibration complete*/
	HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);

	/*Start ADC in DMA mode*/
	HAL_ADC_Start_DMA(&hadc1, (uint32_t*)ADC_Ctrl.ADC_Arr, 3);
}


void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
	if(hadc->Instance == ADC1){
		ADC_Read_Data(&ADC_Ctrl);
	}
}

