/*
 * Delay.c
 *
 *  Created on: 23-May-2026
 *      Author: Vivek chadhuvula
 */

#include "Delay.h"


struct Delay Delay;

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
