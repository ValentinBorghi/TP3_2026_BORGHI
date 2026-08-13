#include "teclado.h"


// Variables de estado privadas
static EstadoTeclado_t estadoActual = ESTADO_INIT;
char teclaDetectada = 0;
static uint32_t baseTiempo;



// Arreglo de Filas
static GPIO_Config filas[4] = {
    {TCL_GPIO_F1, TCL_PIN_F1},
    {TCL_GPIO_F2, TCL_PIN_F2},
    {TCL_GPIO_F3, TCL_PIN_F3},
    {TCL_GPIO_F4, TCL_PIN_F4}
};

// Arreglo de Columnas
static GPIO_Config columnas[4] = {
    {TCL_GPIO_C1, TCL_PIN_C1},
    {TCL_GPIO_C2, TCL_PIN_C2},
    {TCL_GPIO_C3, TCL_PIN_C3},
    {TCL_GPIO_C4, TCL_PIN_C4}
};


static const char mapaTeclas[4][4] = {
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'*', '0', '#', 'D'}
};


// Inicializacion del Teclado
void TECLADO_Init(void) {

    // Habilitar Relojes de los Puertos
    RCC_AHB1PeriphClockCmd(TCL_RCC_GPIO_FILAS | TCL_RCC_GPIO_COLUMNAS , ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;

    // Configurar Filas como Salidas
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;

    for (int i = 0; i < 4; i++) {
        GPIO_InitStructure.GPIO_Pin = filas[i].pin;
        GPIO_Init(filas[i].port, &GPIO_InitStructure);
        GPIO_SetBits(filas[i].port, filas[i].pin);
    }

    // Configurar Columnas como Entradas
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;

    for (int j = 0; j < 4; j++) {
        GPIO_InitStructure.GPIO_Pin = columnas[j].pin;
        GPIO_Init(columnas[j].port, &GPIO_InitStructure);
    }
}

// Barrido del teclado
char TECLADO_Leer(void) {

	for (int k = 0; k < 4; k++) {

		GPIO_ResetBits(filas[k].port, filas[k].pin);

	    for (int i = 0; i < 4; i++){
	        if (GPIO_ReadInputDataBit(columnas[i].port, columnas[i].pin) == 0) {
	        	GPIO_SetBits(filas[k].port, filas[k].pin);
	        	return mapaTeclas[k][i];
	        }
	    }
	    GPIO_SetBits(filas[k].port, filas[k].pin);
	}
	return '\0';
}


// FSM del teclado
char TECLADO_FMS(void) {

	static char teclaActual = '\0';
	char teclaRetorno = '\0';

    switch (estadoActual) {
        case ESTADO_INIT:
            estadoActual = ESTADO_DETECCION;
            break;

        case ESTADO_DETECCION:{
            teclaDetectada = TECLADO_Leer();
            if (teclaDetectada != '\0'){
            	estadoActual = ESTADO_DEBOUNCE;
            	baseTiempo = Get_Systick();
            }
            break;
        }

        case ESTADO_DEBOUNCE:{
        	if (Get_Systick() - baseTiempo > 20){
        		estadoActual = ESTADO_CONFIRMACION;
        		}
            break;
        }

        case ESTADO_CONFIRMACION:{
        	teclaActual = TECLADO_Leer();
        	if (teclaActual == teclaDetectada){
                teclaRetorno = teclaDetectada;
                estadoActual = ESTADO_ESPERO_LIBERACION;
        	}
        	else{
        		estadoActual = ESTADO_INIT;
        	}
            break;
        }

        case ESTADO_ESPERO_LIBERACION:{
            if (TECLADO_Leer() == '\0') {
                estadoActual = ESTADO_DETECCION;
            }
            break;
        }
    }
    return teclaRetorno;
}
