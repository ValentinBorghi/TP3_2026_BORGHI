#include "Menu.h"


static MenuEstado estadoActual = MENU_MAIN;
static uint8_t posicionCursor = 0;           		// Opción seleccionada (0 a 3)
static uint8_t offsetPantalla = 0;      		// Qué opción se dibuja en la línea 1 (para el scroll)
static uint32_t ultimoSegundo = 0;
static uint8_t backlight = 1;     				// 1 = ON, 0 = OFF
static char ultimaTecla = '-';          		// Guarda la última tecla para el submenú 1
static uint8_t dibujo = 1;

static const char* titulos[NUM_OP] = {
    "1.Tecla         ",
    "2.Backlight     ",
    "3.Contador      ",
    "4.Datos Alumno  ",
    "5.Datos Materia "
};


void MENU_Init(void) {
    estadoActual = MENU_MAIN;
    posicionCursor = 0;
    offsetPantalla = 0;
    dibujo = 1;

    RCC_AHB1PeriphClockCmd(LCD_RCC_GPIO_BLACKLIGHT, ENABLE);
    GPIO_SetBits(LCD_GPIO_BLACKLIGHT, LCD_PIN_BLACKLIGHT);
    backlight = 1;

}

void MENU_FMS(char teclaActual){
	uint8_t flag_refrescar = 0;


	if (teclaActual == '#') {
		GPIO_SetBits(LCD_GPIO_BLACKLIGHT, LCD_PIN_BLACKLIGHT);
	    backlight = 1;
	    flag_refrescar = 1;
	    }
	else if (teclaActual == '*') {
	    GPIO_ResetBits(LCD_GPIO_BLACKLIGHT, LCD_PIN_BLACKLIGHT);
	    backlight = 0;
	    flag_refrescar = 1;
	    }


	 switch (estadoActual) {

	 	 case MENU_MAIN:{
	 		 if (teclaActual == 'B') {
	 			 if (posicionCursor < NUM_OP - 1) {
	 				posicionCursor++;
	                if (posicionCursor >= offsetPantalla + LCD_FILAS){
	                	offsetPantalla++;
	                }
	 			 }
	             else {
	 				posicionCursor = 0;
	                offsetPantalla = 0;
	             }
	             flag_refrescar = 1;
	 		 }
	         else if (teclaActual == 'A') {
	        	 if (posicionCursor > 0) {
	        		 posicionCursor--;
	                 if (posicionCursor < offsetPantalla) {
	                	 offsetPantalla--;
	                 }
	             }
	        	 else {
	        		 posicionCursor = NUM_OP - 1;
	                 offsetPantalla = NUM_OP - LCD_FILAS;
	             }
	                flag_refrescar = 1;
	         }
	         else if (teclaActual == 'C') {
	        	 if (posicionCursor == 0) estadoActual = SUB_MENU_TECLA;
	        	 else if (posicionCursor == 1) estadoActual = SUB_MENU_BACKLIGHT;
	        	 else if (posicionCursor == 2) estadoActual = SUB_MENU_CONTADOR;
	        	 else if (posicionCursor == 3) estadoActual = SUB_MENU_DTO_ALUMNO;
	        	 else if (posicionCursor == 4) estadoActual = SUB_MENU_DTO_MATERIA;

	        	 LCD_clrscr();
	        	 dibujo = 1;
	        	 break;
	         }
	 		 if (flag_refrescar || dibujo) {
	 		     Dibujar_Menu(titulos, NUM_OP, posicionCursor, offsetPantalla);
	 		     flag_refrescar = 0;
	 		     dibujo = 0;
	 		 }
	 		 break;
	 	 }

	 	case SUB_MENU_TECLA:{
	 		if (teclaActual == 'D') {
	 			estadoActual = MENU_MAIN;
	 	        LCD_clrscr();
	 	        dibujo = 1;
	 	        break;
	 		}
	 		else if (teclaActual != '\0' && teclaActual != '#' && teclaActual != '*') {
	 	        ultimaTecla = teclaActual;
	 	        flag_refrescar = 1;
	 	    }
	 		if (flag_refrescar || dibujo) {
	 		        char buf[LCD_COLUMNAS];
	 		        sprintf(buf, "Tecla: %c", ultimaTecla);
	 		        const char *lineas[] = { buf, "D: Salir" };
	 		        Dibujar_SubMenu(lineas, 2);
	 		        flag_refrescar = 0;
	 		        dibujo = 0;
	 		    }
	 		    break;
	 	}
	 	case SUB_MENU_BACKLIGHT:{
	 	    if (teclaActual == 'D') {
	 	        estadoActual = MENU_MAIN;
	 	        LCD_clrscr();
	 	        dibujo = 1;
	 	        break;
	 	    }

	 	    if (flag_refrescar || dibujo) {
	 	        char buf[LCD_COLUMNAS];
	 	        sprintf(buf, "Backlight: %s", backlight ? "ON" : "OFF");
	 	        const char *lineas[] = { buf, "#: Encender", "*: Apagar", "D: Salir" };
	 	        Dibujar_SubMenu(lineas, 4);
	 	        flag_refrescar = 0;
	 	        dibujo = 0;
	 	    }
	 	    break;
	 	}
	 	case SUB_MENU_CONTADOR:{
	 	    if (teclaActual == 'D') {
	 	        estadoActual = MENU_MAIN;
	 	        LCD_clrscr();
	 	        dibujo = 1;
	 	        break;
	 	    }

	 	    if (Get_Seconds() != ultimoSegundo || dibujo) {
	 	    	ultimoSegundo = Get_Seconds();
	 	        char buf[LCD_COLUMNAS];
	 	        sprintf(buf, "Tiempo: %02lu segs", ultimoSegundo);
	 	        const char *lineas[] = { buf, "D: Salir" };
	 	        Dibujar_SubMenu(lineas, 2);
	 	        dibujo = 0;
	 	    }
	 	    break;
	 	}
	 	case SUB_MENU_DTO_ALUMNO:{
	 	    if (teclaActual == 'D') {
	 	        estadoActual = MENU_MAIN;
	 	        LCD_clrscr();
	 	        dibujo = 1;
	 	        break;
	 	    }

	 	    if (dibujo) {
	 	        const char *lineas[] = { "Alumno:","Valentin", "Borghi","D:Salir" };
	 	        Dibujar_SubMenu(lineas, 4);
	 	        dibujo = 0;
	 	    }
	 	    break;
	 	}

	 	case SUB_MENU_DTO_MATERIA:{
	 	    if (teclaActual == 'D') {
	 	        estadoActual = MENU_MAIN;
	 	        LCD_clrscr();
	 	        dibujo = 1;
	 	        break;
	 	    }

	 	    if (dibujo) {
	 	        const char *lineas[] = { "Ing. A. Laiuppa","Ing. B. Palacios", "Tec. Digitales 2","D:Salir" };
	 	        Dibujar_SubMenu(lineas, 4);
	 	        dibujo = 0;
	 	    }
	 	    break;
	 	}

	 }
}

void LCD_Completar_Linea(const char *s){
    uint8_t i = 0;
    while (s[i] != '\0' && i < (LCD_COLUMNAS - 1)) {
        LCD_putc(s[i]);
        i++;
    }
    while (i < (LCD_COLUMNAS - 1)) {
        LCD_putc(' ');
        i++;
    }
}

void Dibujar_Menu(const char *lineas[], uint8_t cantidad, uint8_t cursor, uint8_t offset)
{
    uint8_t fila, indice;
    for (fila = 0; fila < LCD_FILAS; fila++) {
        indice = offset + fila;
        LCD_gotoxy(0, fila);
        if (indice < cantidad){
        	LCD_putc((cursor == indice) ? '>' : ' ');
        	LCD_Completar_Linea(lineas[indice]);
        }
        else{
        	LCD_Completar_Linea('\0');
        }
    }
}


void Dibujar_SubMenu(const char *lineas[], uint8_t cantidad)
{
    uint8_t filaInicio = (LCD_FILAS - cantidad) / 2;
    uint8_t fila;
    for (fila = 0; fila < LCD_FILAS; fila++) {
        LCD_gotoxy(0, fila);
        if (fila >= filaInicio && fila < filaInicio + cantidad) {
            LCD_Completar_Linea(lineas[fila - filaInicio]);
        } else {
            LCD_Completar_Linea("");
        }
    }
}
