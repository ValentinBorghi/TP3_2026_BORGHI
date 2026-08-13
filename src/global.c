#include "global.h"

// Variable estática privada
static volatile uint32_t msContador = 0;
static volatile uint32_t secContador = 0;


void SysTick_Handler(void)
{
	msContador++;
	if( (msContador%1000) == 0){
		secContador++;
	}
}

uint32_t Get_Systick(void)
{
	return msContador;
}

uint32_t Get_Seconds(void)
{
	return secContador;
}

void delay_ms(uint32_t ms)
{
	uint32_t start = msContador;
	while ((msContador - start) < ms);
}

void delay_us(uint32_t us)
{
	uint32_t cycles = us * (SystemCoreClock / 4000000UL);
	while(cycles--) {
		__NOP();
	}
}
