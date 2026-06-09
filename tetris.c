#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<unistd.h>
#include<ctype.h>
#include"teclado.h"
#include"proyectoF.h"

#define FILAS 20
#define COLUMNAS 10
#define MAX_TOP 5

int tablero[FILAS][COLUMNAS] = {0};

typedef struct {
    int matriz[4][4];
    int x, y;
    int tamano;
} Pieza;

Pieza piezas[7]={
    {{{1,1,1,1},{0,0,0,0},{0,0,0,0},{0,0,0,0}},0,0,4}, // I
    {{{1,1,1,0},{0,1,0,0},{0,0,0,0},{0,0,0,0}},0,0,3}, // T
    {{{1,1,1,0},{1,0,0,0},{0,0,0,0},{0,0,0,0}},0,0,3}, // L
    {{{1,1,1,0},{0,0,1,0},{0,0,0,0},{0,0,0,0}},0,0,3}, // J
    {{{1,1,0,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},0,0,2}, // O
    {{{1,1,0,0},{0,1,1,0},{0,0,0,0},{0,0,0,0}},0,0,3}, // Z
    {{{0,1,1,0},{1,1,0,0},{0,0,0,0},{0,0,0,0}},0,0,3}  // S
};

Pieza pieza_actual;
int puntuacion = 0;
int juego_terminado = 0;

void animacion(){
	char carga[] = {'|', '/', '-', '\\'};
	printf("Saliendo ");
			for(int i = 0; i < 20; i++) {
				printf("\b%c", carga[i % 4]);
				fflush(stdout);//carga
				usleep(100000);
			}printf("\b \n");
}

void generar_pieza() {
    pieza_actual = piezas[rand() % 7];
    pieza_actual.x = COLUMNAS / 2 - pieza_actual.tamano / 2;
    pieza_actual.y = 0;
}

int comprobar_colision(int nueva_x, int nueva_y, int matriz_aux[4][4]) {
    for (int i = 0; i < pieza_actual.tamano; i++) {
        for (int j = 0; j < pieza_actual.tamano; j++) {
            if (matriz_aux[i][j] == 1) {
                int tx = nueva_x + j;
                int ty = nueva_y + i;
                if (tx < 0 || tx >= COLUMNAS || ty >= FILAS) 
				return 1;
                if (ty >= 0 && tablero[ty][tx] == 1) 
				return 1;
            }
        }
    }
    return 0;
}

void fijar_pieza() {
    for (int i = 0; i < pieza_actual.tamano; i++) {
        for (int j = 0; j < pieza_actual.tamano; j++) {
            if (pieza_actual.matriz[i][j] == 1) {
                int ty = pieza_actual.y + i;
                int tx = pieza_actual.x + j;
                if (ty >= 0) tablero[ty][tx] = 1;
            }
        }
    }
}

void rotar_pieza() {
    int aux[4][4] = {0};
    int n = pieza_actual.tamano;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            aux[j][n - 1 - i] = pieza_actual.matriz[i][j];
        }
    }
    if (!comprobar_colision(pieza_actual.x, pieza_actual.y, aux)) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                pieza_actual.matriz[i][j] = aux[i][j];
            }
        }
    }
}

void limpiar_lineas() {
    for (int i = FILAS - 1; i >= 0; i--) {
        int completa = 1;
        for (int j = 0; j < COLUMNAS; j++) {
            if (tablero[i][j] == 0) {
                completa = 0;
                break;
            }
        }
        if (completa) {
            puntuacion += 100;
            sonido_linea();
            for (int k = i; k > 0; k--) {
                for (int j = 0; j < COLUMNAS; j++) {
                    tablero[k][j] = tablero[k - 1][j];
                }
            }
            for (int j = 0; j < COLUMNAS; j++) tablero[0][j] = 0;
            i++; 
        }
    }
}

void dibujar() {
    limpiarpantalla();
    int visual[FILAS][COLUMNAS] = {0};
    for (int i = 0; i < FILAS; i++)
        for (int j = 0; j < COLUMNAS; j++)
            visual[i][j] = tablero[i][j];

    for (int i = 0; i < pieza_actual.tamano; i++) {
        for (int j = 0; j < pieza_actual.tamano; j++) {
            if (pieza_actual.matriz[i][j] == 1) {
                int ty = pieza_actual.y + i;
                int tx = pieza_actual.x + j;
                if (ty >= 0 && ty < FILAS && tx >= 0 && tx < COLUMNAS) {
                    visual[ty][tx] = 1;
                }
            }
        }
    }

    printf("PUNTUACION ACTUAL: %d\n", puntuacion);
    printf("=============\n");
    for (int i = 0; i < FILAS; i++) {
        printf("|");
        for (int j = 0; j < COLUMNAS; j++) {
            if (visual[i][j] == 1) printf("X");
            else printf(" ");
        }
        printf("|\n");
    }
    printf("============\n");
    printf("Q: Salir al Menu Principal\n");
}

//puntajes

void guardar_puntaje(int puntos) {
    FILE *archivo = fopen("puntajes.txt", "a"); 
    if (archivo != NULL) {
        fprintf(archivo, "%d\n", puntos);
        fclose(archivo);
    }
}

void mostrar_mejores_puntajes() {
    limpiarpantalla();
    printf("============================\n");
    printf("      MEJORES PUNTAJES       \n");
    printf("============================\n");

    FILE *archivo = fopen("puntajes.txt", "r");
    int puntajes[100];
    int total = 0;

    if (archivo != NULL) {
        while (fscanf(archivo, "%d", &puntajes[total]) != EOF) {
            total++;
            if (total >= 100) 
			break; 
        }
        fclose(archivo);
    }

    if (total == 0) {
        printf(" Aun no hay puntajes registrados. ¡Se el primero!\n");
    } else {
        for (int i = 0; i < total - 1; i++) {
            for (int j = 0; j < total - i - 1; j++) {
                if (puntajes[j] < puntajes[j + 1]) {
                    int aux = puntajes[j];
                    int a = puntajes[j + 1];
                    puntajes[j] = puntajes[j + 1];
                    puntajes[j + 1] = aux;
                }
            }
        }

        int limite = (total < MAX_TOP) ? total : MAX_TOP;
        for (int i = 0; i < limite; i++) {
            printf("  PUESTO %d: %d puntos\n", i + 1, puntajes[i]);       }
    }

    printf("===================================\n\n");
}

void mostrar_instrucciones() {
    limpiarpantalla();
    printf("================================================\n");
    printf("           INSTRUCCIONES DE TETRIS              \n");
    printf("================================================\n");
    printf(" El objetivo es acomodar las piezas caedizas de \n");
    printf(" manera que rellenes lineas horizontales completas.\n");
    printf(" Cuando completas una linea, desaparece y ganas 100 pts.\n\n");
    printf(" CONTROLES:\n");
    printf("  [A]               : Mover pieza a la izquierda\n");
    printf("  [D]               : Mover pieza a la derecha\n");
    printf("  [S]               : Caida rapida de la pieza\n");
    printf("  [W]               : Rotar la pieza 90 grados\n");
    printf("  [Q]               : Salir del juego actual\n\n");
    printf(" El juego termina si las piezas llegan al techo.\n");
    printf("================================================\n\n");
}

void jugar() {
    for (int i = 0; i < FILAS; i++)
        for (int j = 0; j < COLUMNAS; j++)
            tablero[i][j] = 0;

    puntuacion = 0;
    juego_terminado = 0;
    generar_pieza();
    sonido_inicio();

    int velocidad_caida = 0;

    while (!juego_terminado) {

        if (tecla_presionada()) {
            char tecla = tolower(leer_tecla());

            if (tecla == 'q')
                juego_terminado = 1;

            if (tecla == 'a') {
                if (!comprobar_colision(
                        pieza_actual.x - 1,
                        pieza_actual.y,
                        pieza_actual.matriz)) {
                    pieza_actual.x--;
                    sonido_mover();
                }
            }

            if (tecla == 'd') {
                if (!comprobar_colision(
                        pieza_actual.x + 1,
                        pieza_actual.y,
                        pieza_actual.matriz)) {
                    pieza_actual.x++;
                    sonido_mover();
                }
            }

            if (tecla == 's') {
                if (!comprobar_colision(
                        pieza_actual.x,
                        pieza_actual.y + 1,
                        pieza_actual.matriz)) {
                    pieza_actual.y++;
                }
            }

            if (tecla == 'w') {
                rotar_pieza();
                sonido_mover();
            }
        }

        velocidad_caida++;

        if (velocidad_caida>=15) {
            if (!comprobar_colision(
                    pieza_actual.x,
                    pieza_actual.y + 1,
                    pieza_actual.matriz)) {

                pieza_actual.y++;
            }
            else {
                fijar_pieza();
                limpiar_lineas();
                generar_pieza();

                if (comprobar_colision(
                        pieza_actual.x,
                        pieza_actual.y,
                        pieza_actual.matriz)) {

                    juego_terminado = 1;
                }
            }

            velocidad_caida = 0;
        }

        dibujar();
	dormir_ms(50);
    }

    sonido_gameover();

    printf("\n===================================\n");
    printf("            ¡GAME OVER!            \n");
    printf("===================================\n");
    printf(" Lograste una puntuacion de: %d pts\n", puntuacion);
    printf("===================================\n");

    guardar_puntaje(puntuacion);
}int main() {
    sonido();
    srand(time(NULL));
    int opc=0;
    while(opc!=4){
        printf("===================================\n");
        printf("          M E N U  T E T R I S     \n");
        printf("===================================\n");
        printf("  1. Comenzar a Jugar\n");
        printf("  2. Ver Mejores Puntajes (TOP 5)\n");
        printf("  3. Instrucciones de Juego\n");
        printf("  4. Salir del Programa\n");
        printf("===================================\n");
        printf(" Seleccione una opcion (1-4): ");
	scanf("%d",&opc);

        switch (opc) {
            case 1: 
		    jugar();
		    dormir_ms(50);
		    break;
            case 2: 
		    mostrar_mejores_puntajes();
		    break;
            case 3: 
		    mostrar_instrucciones(); 
		    break;
            case 4: 
                limpiarpantalla();
                printf("\n¡Gracias por jugar Tetris! Hasta luego.\n\n");
		animacion();
		limpiarpantalla(); 
	break;
            default: 
	break;
        }
    }
    return 0;
}
/*
 *    _
       .__(.)< (MEOW)
        \___)   
 ~~~~~~~~~~~~~~~~~figura*/
