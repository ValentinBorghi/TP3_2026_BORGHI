#include "global.h"

// Variable estática privada
static volatile uint32_t systick_ms = 0;      // Contador de milisegundos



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
	return systick_ms/1000;
}

void Update_Segundos(void)
{
}

void delay_ms(uint32_t ms)
{
	uint32_t start = Get_Systick();
	while ((Get_Systick() - start) < ms);
}

void delay_us(uint32_t us)
{
	volatile uint32_t count = us * 28;
	while (count--);
}
