/**
  ******************************************************************************
  * @file    main.c
  * @author  Borghi Valentin
  * @version V1.0
  * @date    12-Agosto-2026
  * @brief   Default main function.
  ******************************************************************************
*/

#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h"
#include "global.h"
#include "LCD.h"
#include "teclado.h"
#include "Menu.h"
			

int main(void)
{
	    SystemInit();
	    SystemCoreClockUpdate();
	    SysTick_Config(SystemCoreClock/1000);

	    LCD_init();
	    TECLADO_Init();

	    uint32_t contador_pulsos = 0;

	        while (1) {
	            char tecla = TECLADO_FMS();
	            if (tecla != '\0') {
	                contador_pulsos++;
	                char buf[LCD_COLUMNAS];
	                sprintf(buf, "Tecla:%c Cnt:%lu", tecla, contador_pulsos);
	                LCD_gotoxy(0, 0);
	                LCD_puts(buf);
	            }
	        }

}
