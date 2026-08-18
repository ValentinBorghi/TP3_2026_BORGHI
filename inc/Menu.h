#ifndef MENU_H_
#define MENU_H_

#include <stdint.h>
#include "global.h"
#include "LCD.h"

// Definiciones de puertos, pines y CLK para el blacklight.
#define LCD_RCC_GPIO_BLACKLIGHT 	RCC_AHB1Periph_GPIOD
#define LCD_GPIO_BLACKLIGHT			GPIOD
#define LCD_PIN_BLACKLIGHT			GPIO_Pin_8

// Varibales para la funcion graficar. Adaptable a la cantidad de lineas, filas y opcioes.
#define NUM_OP		5
#define LCD_COLUMNAS 20
#define LCD_FILAS 4


// Declaracion de funiciones.
void MENU_Init(void);

void MENU_FMS(char teclaActual);

void LCD_completar_Linea(const char *s);

void Dibujar_Menu(const char *lineas[], uint8_t cantidad, uint8_t cursor, uint8_t offset);

void Dibujar_SubMenu(const char *lineas[], uint8_t cantidad);

#endif /* MENU_H_ */
