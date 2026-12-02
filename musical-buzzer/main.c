#include "registers.h"
#include "gpio.h"
#include "timer.h"
#include <stdint.h>
#include "melody.h"

// ARR values
int ARR_values[MELODY_LEN];

const uint16_t freqs[128] = {
    ['C'] = 262,
    ['D'] = 294,
    ['E'] = 330,
    ['F'] = 349,
    ['G'] = 392,
    ['A'] = 440,
    ['B'] = 494
};

void freq2arr(void) {

	for (int i = 0; i < MELODY_LEN; i++) {
		ARR_values[i] = 1000000U / freqs[notes[i]] - 1U;
	}

}

int main(void) {

	gpio_init();
	tim5_init();
	tim2_init();
	freq2arr();

	for (int i = 0; i < MELODY_LEN; i++) {
		// turn on channel 1
		*TIM2_CCER |= 1U;
		// play the note
		*TIM2_ARR = ARR_values[i];
		// duty cycle = 50%
		*TIM2_CCR1 = ARR_values[i] / 2;
                // generate a new event
                *TIM2_EGR |= 1U;
		// light the led
		alt_led_on();
		// delay
		delay_ms(durations[i] * 9 / 10);
		// turn off the led
		alt_led_off();
		// turn off chanel 1
		*TIM2_CCER &= ~1U;
		// wait a tiny bit before next note
		delay_ms(durations[i] / 10);
	}

}
