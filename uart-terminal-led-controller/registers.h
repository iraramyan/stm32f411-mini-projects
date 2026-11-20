#ifndef REGISTERS_H

#define RCC_CR ((volatile unsigned int *)0x40023800)
#define RCC_CFGR ((volatile unsigned int *)0x40023808)
#define RCC_PLLCFGR ((volatile unsigned int *)0x40023804)
#define RCC_AHB1ENR ((volatile unsigned int *)0x40023830)
#define RCC_APB1ENR ((volatile unsigned int *)0x40023840)
#define FLASH_ACR ((volatile unsigned int *)0x40023C00)
#define GPIOA_MODER ((volatile unsigned int *)0x40020000)
#define GPIOA_ODR ((volatile unsigned int *)0x40020014)
#define GPIOA_AFLR ((volatile unsigned int *)0x40020020)
#define USART_SR ((volatile unsigned int *)0x40004400)
#define USART_DR ((volatile unsigned int *)0x40004404)
#define USART_BRR ((volatile unsigned int *)0x40004408)
#define USART_CR1 ((volatile unsigned int *)0x4000440C)

#endif
