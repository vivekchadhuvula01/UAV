/*
 * ADC_Header.h
 *
 *  Created on: 23-May-2026
 *      Author: Vivek chadhuvula
 */

#ifndef SRC_ADC_SENSE_ADC_HEADER_H_
#define SRC_ADC_SENSE_ADC_HEADER_H_

#include "main.h"
#include "adc.h"

/*This enum defines the ADC Channels*/
/*
 *  ADC readings are configured to single ADC with three individual channels for PH_A, PH_B, & PH_C
 * */
#define MAX_Length 3

/************************Define Required Properties/Structures******************************************/


struct ADC_Control{

	volatile uint16_t ADC_PHASE_A;
	volatile uint16_t ADC_PHASE_B;
	volatile uint16_t ADC_PHASE_C;

	volatile uint16_t ADC_Arr[MAX_Length];

};

extern struct ADC_Control ADC_Ctrl;



/************************Define Function Prototypes******************************************/

void ADC_Init();


/*by making this function static inline CPU consider this function as inline function
 * cpu wont waste the extra cpu cycles to go back for this function in memory
 * */
static inline void ADC_Read_Data(struct ADC_Control *vADC_Ctrl)
{
	vADC_Ctrl->ADC_PHASE_A = vADC_Ctrl->ADC_Arr[0];
	vADC_Ctrl->ADC_PHASE_B = vADC_Ctrl->ADC_Arr[1];
	vADC_Ctrl->ADC_PHASE_C = vADC_Ctrl->ADC_Arr[2];
}


 /*TODO: implement logic to actually check whether the floating Phase reaches 50% - 100% of backemf
  * implement Zero-crossing limit chec
1. If the phase is supposed to be floating UP: You wait and check if (ADC_Reading > 2048).

2. If the phase is supposed to be floating DOWN: You wait and check if (ADC_Reading < 2048).
  *  */

#endif /* SRC_ADC_SENSE_ADC_HEADER_H_ */
