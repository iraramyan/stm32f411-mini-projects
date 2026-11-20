#include "clock.h"
#include "registers.h"


void clock_init (void) {

	// set the clock to 50MHz (arbitrary choice)

	// turn on HSE (25MHz oscillator)
	*RCC_CR |= (1U << 16);
	// wait until HSE is ready
	while (!(*RCC_CR & (1U << 17))) {}
	// after it's ready, switch to it
	*RCC_CFGR &= ~3U;
	*RCC_CFGR |= 1U;
	// check if it became the system clock, proceed after
	while (!(*RCC_CFGR & (1U << 2))) {}

	// accelerate the clock (set up PLL)
	// M = 25
	*RCC_PLLCFGR &= ~(63U);
	*RCC_PLLCFGR |= 25U;
	// N = 100
	*RCC_PLLCFGR &= ~(511U << 6);
	*RCC_PLLCFGR |= (100U << 6);
	// P = 2
	*RCC_PLLCFGR &= ~(3U << 16);

	// select HSE as PLL source
	*RCC_PLLCFGR |= (1U << 22);

	// enable CPU waits for Flash
	*FLASH_ACR &= ~15U;
	*FLASH_ACR |= 3U;

	// turn on PLL
	*RCC_CR |= (1U << 24);
	// wait until PLL is ready
	while (!(*RCC_CR & (1U << 25))) {}
	// switch to PLL
	*RCC_CFGR &= ~3U;
	*RCC_CFGR |= 2U;
	// confirm it's the system clock
	while (!(*RCC_CFGR & (2U << 2))) {}

	// done!!
}
