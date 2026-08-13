#ifndef GLOBAL_H_
#define GLOBAL_H_

// 1. Dependencias del hardware (SPL)
#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"

// 2. Dependencias estándar de C
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#define TCL_RCC_GPIO_BLACKLIGHT 	RCC_AHB1Periph_GPIOD
#define TCL_GPIO_BLACKLIGHT			GPIOD
#define TCL_PIN_BLACKLIGHT			GPIO_Pin_8


void SysTick_Handler(void);
uint32_t Get_Systick(void);
uint32_t Get_Seconds(void);
void delay_ms(uint32_t ms);
void delay_us(uint32_t us);

#endif /* GLOBAL_H_ */
