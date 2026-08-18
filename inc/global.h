#ifndef GLOBAL_H_
#define GLOBAL_H_

// Dependencias
#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"

#include <stdint.h>
#include <string.h>
#include <stdio.h>

// Declaracion de funicones.
void SysTick_Handler(void);
uint32_t Get_Systick(void);
uint32_t Get_Seconds(void);
void delay_ms(uint32_t ms);
void delay_us(uint32_t us);

#endif /* GLOBAL_H_ */
