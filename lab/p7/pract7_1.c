/*
    Tablero de buscaminas
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define NMINAS 10
#define MINA 9 // pistas 0-8, mina 9

// rellena el tabloro con minas aleatorias
void rellenar(int m[][SIZE]){
    int fil, col;
    // genera 10 minas
    for (int i = 0; i < NMINAS; i++){
        do{
            fil = rand() % SIZE;
            col = rand() % SIZE;
        } while (m[fil][col] == MINA);
        m[fil][col] = MINA;
        printf("Mina en %d,%d\n", fil, col);
    }
    // alternativa
    /*
    int i = 0;
    while (i < NMINAS){
        fil = rand() % SIZE;
        col = rand() % SIZE;
        if (m[fil][col] != MINA){
            m[fil][col] = MINA;
            i++;
        }
    }
    */
}

// imprime el tablero completo
void imprimir(int m[][SIZE]){
    // cabecera
    printf("    ");
    for (int j = 0; j < SIZE; j++)
        printf("%d ", j);
    printf("\n");
    // cuerpo
    for (int i = 0; i < SIZE; i++){
        printf("%d ", i); // cabecera de fila
        for (int j = 0; j < SIZE; j++)
            if (m[i][j] == MINA)
                printf("* ");
            else
                printf("  ");
        printf("\n");
    }
}

int main(){
    int tablero[SIZE][SIZE] = {0};
    srand(time(NULL));
    rellenar(tablero);
    imprimir(tablero);
    return 0;
}