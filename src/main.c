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
	    // 2. Inicialización de Módulos
	    LCD_init();
	    TECLADO_Init();
	    MENU_Init(); 		// Arranca el menú y dibuja la pantalla principal

	    char tecla_actual;

	    // 3. Bucle Principal No Bloqueante
	    while(1) {

	    // El teclado revisa sus tiempos (20ms debounce) y devuelve la tecla
	    tecla_actual = TECLADO_FMS();

	    // El menú evalúa la tecla y gestiona la pantalla/backlight
	    MENU_FMS(tecla_actual);

	    // Se encarga de incrementar Segundos_Globales cada 1000ms
	    Update_Segundos();
	        }
	    return 0;

}
