#include "gpio.h"
#include "registers.h"
#include <stdint.h>

int led = 1;

void gpio_init(void) {

	// enable GPIOA clock
	*RCC_AHB1ENR |= 1U;

	// set PA0 to AF
	*GPIOA_MODER &= ~3U;
	*GPIOA_MODER |= 2U;
	// set PA1-PA3 to output mode
	*GPIOA_MODER &= ~(3U << 2);
	*GPIOA_MODER &= ~(3U << 4);
	*GPIOA_MODER &= ~(3U << 6);
	*GPIOA_MODER |= (21U << 2U);
	// select AF01 as AF
	*GPIOA_AFRL &= ~15U;
	*GPIOA_AFRL |= 1U;
}

void alt_led_on(void) {
	*GPIOA_ODR |= (1U << led);
}

void alt_led_off(void) {
	*GPIOA_ODR &= ~(1U << led);
	if (led == 3) {
		led = 1;
	}
	else {
		led++;
	}

}

