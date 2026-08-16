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

	    delay_ms(2000);

	    TECLADO_Init();
	    MENU_Init();
	    LCD_Init();
	    LCD_clrscr();

	    char tecla;


	    while (1) {
	    	tecla = TECLADO_FMS();
	        MENU_FMS(tecla);


	   }
}

