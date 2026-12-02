#ifndef REGISTERS_H
#define REGISTERS_H
#include <stdint.h>

#define GPIOA_MODER ((volatile uint32_t *)0x40020000)
#define GPIOA_ODR ((volatile uint32_t *)0x40020014)
#define GPIOA_AFRL ((volatile uint32_t *)0x40020020)
#define RCC_AHB1ENR ((volatile uint32_t *)0x40023830)
#define RCC_APB1ENR ((volatile uint32_t *)0x40023840)
#define TIM2_CR1 ((volatile uint32_t *)0x40000000)
#define TIM2_EGR ((volatile uint32_t *)0x40000014)
#define TIM2_CCMR1 ((volatile uint32_t *)0x40000018)
#define TIM2_CCER ((volatile uint32_t *)0x40000020)
#define TIM2_CNT ((volatile uint32_t *)0x40000024)
#define TIM2_PSC ((volatile uint32_t *)0x40000028)
#define TIM2_ARR ((volatile uint32_t *)0x4000002C)
#define TIM2_CCR1 ((volatile uint32_t *)0x40000034)

#define TIM5_CR1 ((volatile uint32_t *)0x40000C00)
#define TIM5_EGR ((volatile uint32_t *)0x40000C14)
#define TIM5_CNT ((volatile uint32_t *)0x40000C24)
#define TIM5_PSC ((volatile uint32_t *)0x40000C28)
#define TIM5_ARR ((volatile uint32_t *)0x40000C2C)

#endif
