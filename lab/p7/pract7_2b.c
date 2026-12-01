/*
    Añade las pistas al buscaminas
    Una pista es un número de 0 a 8 que indica cuántas minas hay 
    alrededor de esa casilla.
    Alternativa sin marco, comprobando límites
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE     10 //tamaño del tablero
#define NMINAS   10
#define MINA     9 // pistas 0-8, mina 9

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
}

// cuenta cuántas minas hay alrededor de (i,j)
int alrededor(int m[][SIZE], int i, int j){
    int total = 0;
    // tambien directamente ni y nj sobre los bucles
    // for (int ni = i-1; ni <= i+1; ni++)
    for (int di = -1; di <= 1; di++){
        for (int dj = -1; dj <= 1; dj++){
            int ni = i + di; // fila vecina (neighbor-i)
            int nj = j + dj; // columna vecina (neighbor-j)
            if (ni >= 0 && ni < SIZE && nj >= 0 && nj < SIZE 
                && m[ni][nj] == MINA)
                total++;
        }
    }   
    return total;
}

// añade las pistas al tablero
void add_pistas(int m[][SIZE]){
    for (int i = 0; i < SIZE; i++){
        for (int j = 0; j < SIZE; j++){
            if (m[i][j] != MINA)
                m[i][j] = alrededor(m, i, j);
        }
    }
}

// imprime el tablero completo
void imprimir(int m[][SIZE]){
    // cabecera
    printf("   ");
    for (int j = 0; j < SIZE; j++)
        printf("%d ", j);
    printf("\n");
    // cuerpo
    for (int i = 0; i < SIZE; i++){
        printf("%2d ", i); // cabecera de fila
        for (int j = 1; j < SIZE; j++)
            if (m[i][j] == MINA)
                printf("* ");
            else
                printf("%d ", m[i][j]);
        printf("\n");
    }
}


// Programa principal

int main(){
    int tablero[SIZE][SIZE] = {0};
    srand(time(NULL));
    rellenar(tablero);
    add_pistas(tablero); 
    imprimir(tablero);
    return 0;
}