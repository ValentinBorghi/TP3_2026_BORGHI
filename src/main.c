/**
  ******************************************************************************
  * @file    main.c
  * @author  Ac6
  * @version V1.0
  * @date    01-December-2013
  * @brief   Default main function.
  ******************************************************************************
*/

#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h"
#include "global.h"
#include "LCD.h"
			

int main(void)
{
	    SystemInit();
	    SystemCoreClockUpdate();
	    SysTick_Config(SystemCoreClock/1000);
	    LCD_init();
	    LCD_WriteString(0,0,"Estoy");
	    LCD_WriteString(0,1,"Funcionando");
	    LCD_WriteString(0,2,"Gran");
	    LCD_WriteString(0,3,"Logro");
	    while(1);
	    return 0;

}
