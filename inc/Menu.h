#ifndef MENU_H_
#define MENU_H_

#include <stdint.h>
#include "global.h"
#include "LCD.h"

#define LCD_RCC_GPIO_BLACKLIGHT 	RCC_AHB1Periph_GPIOD
#define LCD_GPIO_BLACKLIGHT			GPIOD
#define LCD_PIN_BLACKLIGHT			GPIO_Pin_8

#define NUM_OP		5
#define LCD_COLUMNAS 20
#define LCD_FILAS 4


// Definimos los estados del menú
typedef enum {
    MENU_MAIN,
    SUB_MENU_TECLA,
    SUB_MENU_BACKLIGHT,
    SUB_MENU_CONTADOR,
    SUB_MENU_DTO_ALUMNO,
    SUB_MENU_DTO_MATERIA
} MenuEstado;

void MENU_Init(void);

void MENU_FMS(char teclaActual);

void LCD_completar_Linea(const char *s);

void Dibujar_Menu(const char *lineas[], uint8_t cantidad, uint8_t cursor, uint8_t offset);

void Dibujar_SubMenu(const char *lineas[], uint8_t cantidad);

#endif /* MENU_H_ */
