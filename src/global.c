#include "global.h"

// Variable estática privada
static volatile uint32_t systick_ms = 0;      // Contador de milisegundos
static volatile uint32_t segundosGlobales = 0;
static volatile uint32_t localSystickSegundos = 0;


void Update_Segundos(void)
{
	if (Get_Systick() - localSystickSegundos >= 1000){
			localSystickSegundos = Get_Systick();
			segundosGlobales++;
		}
}
void SysTick_Handler(void)
{
	systick_ms++;
}

uint32_t Get_Systick(void)
{
	return systick_ms;
}

uint32_t Get_Seconds(void)
{
	return segundosGlobales;
}

void delay_ms(uint32_t ms)
{
	uint32_t start = Get_Systick();
	while ((Get_Systick() - start) < ms);
}

void delay_us(uint32_t us)
{
	us *= (SystemCoreClock / 1000000) / 4;
	while(us--) {
	__NOP();
	}
}
