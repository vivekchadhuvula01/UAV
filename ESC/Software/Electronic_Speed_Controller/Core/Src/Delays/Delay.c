/*
 * Delay.c
 *
 *  Created on: 23-May-2026
 *      Author: Vivek chadhuvula
 */

#include "Delay.h"


struct Delay Delay;

void DWT_Init(void)
{
	CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
	DWT->CYCCNT      = 0; /*Cycle count set to zero*/
	DWT->CTRL		 = DWT_CTRL_CYCCNTENA_Msk;  /*start the counter*/
}


void Delay_us(uint32_t delay)
{
	uint32_t start = DWT->CYCCNT;
	uint32_t delay_ticks = (delay) * (SystemCoreClock / 1000000);
	while( (DWT->CYCCNT - start) < delay_ticks ){}
}



void Delay_ms(uint16_t vDelay)
{
	Delay.Delay_Cntr_t = vDelay;
}

void Delay_ISR()
{
	while(Delay.Delay_Cntr_t != 0)
	{
		Delay.Delay_Cntr_t--;
	}
}


