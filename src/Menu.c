#include "Menu.h"


// Definimos los estados del menú
typedef enum {
    MENU_MAIN,
    SUB_MENU_TECLA,
    SUB_MENU_BACKLIGHT,
    SUB_MENU_CONTADOR,
    SUB_MENU_DTO_ALUMNO,
    SUB_MENU_DTO_MATERIA
} MenuEstado_t;

// Variables estaticas del modulo.
static MenuEstado_t estadoActual = MENU_MAIN;
static uint8_t posicionCursor = 0;
static uint8_t offsetPantalla = 0;      		// Qué opción se dibuja en la línea 1 (para el scroll)
static uint32_t ultimoSegundo = 0;
static uint8_t backlight = 1;
static char ultimaTecla = '-';          		// Guarda la última tecla para el submenú 1
static uint8_t dibujo = 1;

// Arreglo con los titulos de cada sub-menu
static const char* titulos[NUM_OP] = {
    "1.Tecla         ",
    "2.Backlight     ",
    "3.Contador      ",
    "4.Datos Alumno  ",
    "5.Datos Materia "
};

// Inicializacion del teclado, posicion y activacion del blacklight.
void MENU_Init(void) {
    estadoActual = MENU_MAIN;
    posicionCursor = 0;
    offsetPantalla = 0;
    dibujo = 1;

    RCC_AHB1PeriphClockCmd(LCD_RCC_GPIO_BLACKLIGHT, ENABLE);
    GPIO_SetBits(LCD_GPIO_BLACKLIGHT, LCD_PIN_BLACKLIGHT);
    backlight = 1;

}

//Maquina de estados del menu.
void MENU_FMS(char teclaActual){
	uint8_t flag_refrescar = 0;

	//Control independiendete del blacklight.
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

	 		 // Tecla B nos desplazamos hacia abajo, o subimos todo el menu.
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
	 		 //Tecla A nos desplazamos hacia arriba, o bajamos todo el menu.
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
	 		 //Tecla C seleccionamos el menu donde estemos parados con el cursor >.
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

	 	 // Sub menu tecla, guarda y muestre el valor de la ultima tecla, despreciando # y *.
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
	 	 //Sub menu blacklight. Muestra condicion y teclas para encendido y apagado.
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
	 	 //Sub menu contador. Comeinza a contar desde el llamdo a MENU_Init(), hasta el desborde.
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
	 	 // Sub menu Dtos. Alumno, si se desea cambiar, solo hay que modicar el arreglo lineas.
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
	 	 // Sub menu Dtos. Materia, si se desea modificar, solo hay que cambiar el arreglo lineas.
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

// Funcion diseñada para compelar las columnas restantes de cada fila con especios en blanco.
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
// Funcion diseñada para Dibujar el menu principal, con mas opciones que filas en el LCD, agregando el cursor >.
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
// Funcion diseñada para Dibujar los sub menus, con opciones de igual o menor cantidad que las filas del LCD.
// Centrandolas verticalmente y justificandolas a la izquierda de ser posible.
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
