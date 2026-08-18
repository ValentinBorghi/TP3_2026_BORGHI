#include "global.h"

// Variable estática del modulo.
static volatile uint32_t msContador = 0;
static volatile uint32_t secContador = 0;

// Manejador de interrupciones Systick, aumenta cada 1ms. incrementa variables de tiempo globales.
void SysTick_Handler(void)
{
	msContador++;
	if( (msContador%1000) == 0){
		secContador++;
	}
}

// Contador desde la incializacion es milisegundos.
uint32_t Get_Systick(void)
{
	return msContador;
}

//Contador desde la inicializacion en segundos.
uint32_t Get_Seconds(void)
{
	return secContador;
}

//Delay bloqueanten milisegundos por Systick.
void delay_ms(uint32_t ms)
{
	uint32_t start = msContador;
	while ((msContador - start) < ms);
}

//Deley bloqueante en microsegundo por Systick.
void delay_us(uint32_t us)
{
	uint32_t cycles = us * (SystemCoreClock / 4000000UL);
	while(cycles--) {
		__NOP();
	}
}
