/*
 * Delay.h
 *
 *  Created on: 23-May-2026
 *      Author: Vivek chadhuvula
 */

#ifndef SRC_DELAYS_DELAY_H_
#define SRC_DELAYS_DELAY_H_

#include "main.h"

struct Delay{
	volatile uint16_t Delay_Cntr_t;  /*two byte delay cntr*/
	volatile uint32_t Delay_Cntr_f; /* four byte delay cntr*/
};

extern struct Delay Delay;

void Delay_ms(uint16_t vDelay); /* delay function in ms*/

void Delay_ISR();  /* keep this function in systick_handler */

/*for micro second  we use DWT registers (Data Watchpoint and Trace counter) */
void DWT_Init(void);

void Delay_us(uint32_t delay);

#endif /* SRC_DELAYS_DELAY_H_ */
