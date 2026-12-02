#include "timer.h"
#include "registers.h"
#include <stdint.h>

void tim2_init(void) {
	// enable TIM2 clock
	*RCC_APB1ENR |= 1U;

	// set PSC
	*TIM2_PSC = 15;
	// set ARR
	*TIM2_ARR = 999;
	// generate an update event
	*TIM2_EGR |= 1U;
	// enable ARR preload
	*TIM2_CR1 |= (1U << 7);

	// set CCMR1 (channel 1) to output mode
	*TIM2_CCMR1 &= ~3U;
	// set CCMR1 to PWM mode 1
	*TIM2_CCMR1 &= ~(7U << 4);
	*TIM2_CCMR1 |= (6U << 4);
	// enable preload for ccr1
	*TIM2_CCMR1 |= (1U << 3);
	// enable TIM2
	*TIM2_CR1 |= 1U;
}


void tim5_init(void) {
	*RCC_APB1ENR |= (1U << 3);
	*TIM5_PSC = 15;
	*TIM5_ARR = 0xFFFFFFFF;
	*TIM5_EGR |= 1U;
	*TIM5_CR1 |= 1U;

}

// delay ms function
void delay_ms(uint32_t ms) {
	uint32_t start = *TIM5_CNT;
	uint32_t ticks = ms * 1000;
	while (*TIM5_CNT - start < ticks) {}

}
