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

// 3. Prototipos de temporización
void delay_ms(uint32_t ms);
void delay_us(uint32_t us);

// 4. Prototipo para leer el Systick
uint32_t Get_Systick(void);

// 5. Prototipos para el Contador de segundos
void Update_Segundos(void);
uint32_t Get_Seconds(void);

#endif /* GLOBAL_H_ */
