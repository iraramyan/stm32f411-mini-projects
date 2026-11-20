#include <string.h>
#include "registers.h"
#include "clock.h"

/* setup:
PA0: LED
PA2: transmitter
PA3: receiver
*/

void led_on (void) {
	*GPIOA_ODR |= 1U;
}

void led_off (void) {
	*GPIOA_ODR &= ~1U;
}


int main(void) {

	// initalize clock
	clock_init();

	// enable clocks for GPIOA and USART2
	*RCC_AHB1ENR |= 1U;
	*RCC_APB1ENR |= (1U << 17);

	// set PA2 and PA3 to Alternate Function mode
	*GPIOA_MODER &= ~(15U << 4);
	*GPIOA_MODER |= (10U << 4);
	// set PA0 to Output mode
	*GPIOA_MODER &= ~3U;
	*GPIOA_MODER |= 1U;

	// choose USART2 as the alternate function for PA2 and PA3
	*GPIOA_AFLR &= ~(15U << 8);
	*GPIOA_AFLR |= (7U << 8);
	*GPIOA_AFLR &= ~(15U << 12);
	*GPIOA_AFLR |= (7U << 12);

	// I chose 5000 as baud rate, clock is 50MHz => 10000 goes into BRR
	*USART_BRR = 10000;

	// enable transmitter and receiver
	*USART_CR1 |= 12U;

	// enable USART
	*USART_CR1 |= (1U << 13);

	// message if input is not 1 or 0
	const char msg[] = "Only 1/0 inputs are allowed!!\n";
	// length of the message
	int len_msg = strlen(msg);
	// user input
	volatile int input;

	while (1) {

		// wait until there is data to be read
		while (!(*USART_SR & (1U << 5))) {}

		// store the data in input
		input = *USART_DR;

		// check the input
		if (input == '1') {
			led_on();
		}
		else if (input == '0') {
			led_off();
		}
		else {
			// send the error meesage
			for (int i = 0; i < len_msg; i++) {

			// wait until data register is empty
                        while (!(*USART_SR & (1U << 7))) {}

				// put the message bytes in data register
				*USART_DR = msg[i];
			}

		}

	}

}
