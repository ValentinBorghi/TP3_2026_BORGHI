#ifndef __TECLADO_H
#define __TECLADO_H

#include "stm32f4xx.h"
#include "global.h"

typedef enum {
    ESTADO_INIT,
    ESTADO_DETECCION,
    ESTADO_DEBOUNCE,
    ESTADO_CONFIRMACION,
    ESTADO_ESPERO_LIBERACION
} EstadoTeclado_t;

typedef struct {
	GPIO_TypeDef* port;
	uint16_t pin;
} GPIO_Config;

#define TCL_RCC_GPIO_FILAS 		RCC_AHB1Periph_GPIOE
#define TCL_RCC_GPIO_COLUMNAS 	RCC_AHB1Periph_GPIOC | RCC_AHB1Periph_GPIOA

#define TCL_GPIO_F1			GPIOE
#define TCL_PIN_F1			GPIO_Pin_8

#define TCL_GPIO_F2			GPIOE
#define TCL_PIN_F2			GPIO_Pin_9

#define TCL_GPIO_F3			GPIOE
#define TCL_PIN_F3			GPIO_Pin_10

#define TCL_GPIO_F4			GPIOE
#define TCL_PIN_F4			GPIO_Pin_11

#define TCL_GPIO_C1			GPIOC
#define TCL_PIN_C1			GPIO_Pin_0

#define TCL_GPIO_C2			GPIOC
#define TCL_PIN_C2			GPIO_Pin_2

#define TCL_GPIO_C3			GPIOC
#define TCL_PIN_C3			GPIO_Pin_3

#define TCL_GPIO_C4			GPIOA
#define TCL_PIN_C4			GPIO_Pin_0

/* Prototipos de funciones */
void TECLADO_Init(void);
char TECLADO_Leer(void);
char TECLADO_FMS(void);


#endif
