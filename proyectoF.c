#include <pthread.h>
#include <stdbool.h>
#include "proyectoF.h"

typedef struct Nota{
    int freq;
    int dur;
}Nota;

#ifdef _WIN32
#include <windows.h>

void reproducir(int f, int d){
    Beep(f, d);
}

void dormir_ms(int ms){
    Sleep(ms);
}

#else
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void reproducir(int f, int d){
    char cmd[128];
    sprintf(cmd, "beep -f %d -l %d", f, d);
    system(cmd);
}

void dormir_ms(int ms){
    usleep(ms * 1000);
}
#endif 
//nota para quien lo nesecite 
 //no se le puede bajar el volumen 
 //porque no se la verdad todo es culpa de pedro sanchez
 //nota 2 no le muevas a esta libreria nisiquiera yo se como funcionan los hilos 
 //aprendi a usarlos hace dos semanas XD

pthread_t hiloMusica;
void *musica(void *arg){

    Nota tetris[]={
    {659,200},{494,200},{523,200},{587,200},
    {523,200},{494,200},{440,200},
    {440,200},{523,200},{659,200},
    {587,200},{523,200},{494,200},
    {523,200},{587,200},{659,200},
    {523,200},{440,200},{440,400},

    {587,200},{698,200},{880,200},
    {784,200},{698,200},{659,200},
    {523,200},{659,200},{587,200},
    {523,200},{494,200},{494,400},

    {523,200},{587,200},{659,200},
    {523,200},{440,200},{440,400},

    {587,200},{698,200},{880,200},
    {784,200},{698,200},{659,200},
    {523,200},{659,200},{587,200},
    {523,200},{494,200},{494,400}
    };

    int n = sizeof(tetris)/sizeof(Nota);

    while(1){// repetir la canción
        for(int i=0;i<n;i++){
            reproducir(tetris[i].freq,tetris[i].dur);
            usleep(5000);
        }

    }
    return NULL;
}
void sonido(void){
    pthread_create(&hiloMusica,NULL,musica, NULL);
    pthread_detach(hiloMusica);
}
void sonido_inicio(void){
    reproducir(440,200); dormir_ms(50);
    reproducir(554,200); dormir_ms(50);
    reproducir(659,400);
}

void sonido_mover(void){
    reproducir(330,30); // Un pitido sumamente corto para que no trabe el juego
}

void sonido_linea(void){
    reproducir(880,100);
    reproducir(1320,150);
}

void sonido_gameover() {
    reproducir(220,300);
    reproducir(165,500);
}
