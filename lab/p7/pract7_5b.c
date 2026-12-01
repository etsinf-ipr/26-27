/*
    Juego completo. 
    Se descubren todas las celdas posibles
    hasta revelar las pistas en la frontera
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define IN_SIZE  10 //tamaño del tablero interno
#define OUT_SIZE 12 //tamaño del tablero completo (con marco)
#define NMINAS   10
#define MINA     9 // pistas 0-8, mina 9
#define BOOM     999

// rellena el tabloro con minas aleatorias
void rellenar(int m[][OUT_SIZE]){
    int fil, col;
    // genera 10 minas
    for (int i = 0; i < NMINAS; i++){
        do{
            fil = rand() % IN_SIZE + 1;
            col = rand() % IN_SIZE + 1;
        } while (m[fil][col] == MINA);
        m[fil][col] = MINA;
        printf("Mina en %d,%d\n", fil, col);
    }
}

// cuenta cuántas minas hay alrededor de (i,j)
int alrededor(int m[][OUT_SIZE], int i, int j){
    int total = 0;
    // tambien directamente ni y nj sobre los bucles
    // for (int ni = i-1; ni <= i+1; ni++)
    for (int di = -1; di <= 1; di++){
        for (int dj = -1; dj <= 1; dj++){
            int ni = i + di; // fila vecina (neighbor-i)
            int nj = j + dj; // columna vecina (neighbor-j)
            if (m[ni][nj] == MINA)
                total++;
        }
    }   
    return total;
}

// añade las pistas al tablero
void add_pistas(int m[][OUT_SIZE]){
    for (int i = 1; i <= IN_SIZE; i++){
        for (int j = 1; j <= IN_SIZE; j++){
            if (m[i][j] != MINA)
                m[i][j] = alrededor(m, i, j);
        }
    }
}

// imprime el tablero según el etado (oculto o visible)
void imprimir(int m[][OUT_SIZE], int e[][OUT_SIZE]){
    // cabecera
    printf("   ");
    for (int j = 1; j <= IN_SIZE; j++)
        printf("%d ", j);
    printf("\n");
    // cuerpo
    for (int i = 1; i <= IN_SIZE; i++){
        printf("%2d ", i); // cabecera de fila
        for (int j = 1; j <= IN_SIZE; j++)
            if (e[i][j] == 0)
                printf(". ");
            else if (m[i][j] == MINA)
                printf("* ");
            else if (m[i][j] > 0)
                printf("%d ", m[i][j]);
            else
                printf("  ");
        printf("\n");
    }
}

// comprueba si (i,j) está dentro del tablero
int dentro(int i, int j){
    return (i >= 1 && i <= IN_SIZE && j >= 1 && j <= IN_SIZE);
}

// descubre la celda (i,j) con propagación de celdas hasta la frontera
int descubrir(int m[][OUT_SIZE], int e[][OUT_SIZE], int i, int j){
    int di[] = {-1, -1, -1, 0, 0, 1, 1, 1};
    int dj[] = {-1, 0, 1, -1, 1, -1, 0, 1};
    
    // Caso base 1: fuera de límites
    if (!dentro(i, j))
        return 0;
    // Caso base 2: ya visible
    if (e[i][j] == 1) 
        return 0;
    // Caso base 3: mina descubierta
    if (m[i][j] == MINA){
        printf("BOOM! Mina en %d,%d\n", i, j);
        return BOOM; 
    }
    e[i][j] = 1;
    int total = 1;
    // Caso base 4: número, se destapa pero no propaga
    if (m[i][j] > 0)
        return 1;
    // Caso recursivo: si es 0, propaga a todos los vecinos
    for (int k = 0; k < 8; k++){
        int ni = i + di[k];
        int nj = j + dj[k];
        total += descubrir(m, e, ni, nj);
    }
    return total;    
}


int main(){
    int tablero[OUT_SIZE][OUT_SIZE] = {0};
    int estado[OUT_SIZE][OUT_SIZE] = {0}; // 0: oculta, 1: visible
    srand(time(NULL));
    rellenar(tablero);
    add_pistas(tablero);
    int descubiertas = 0;
    do{
        imprimir(tablero, estado);
        int fil, col;
        printf("Introduce fila y columna (0 0 para salir): ");
        scanf("%d %d", &fil, &col);
        if (fil == 0 && col == 0)
            break; // salir del juego y mostrar todas las celdas
        if (fil < 1 || fil > IN_SIZE || col < 1 || col > IN_SIZE)
            printf("Coordenadas fuera de rango\n");
        else 
            descubiertas += descubrir(tablero, estado, fil, col);
    } while (descubiertas < IN_SIZE*IN_SIZE - NMINAS);
    
    // descubre todas para reaprovechar la misma funcion de imprimir
    int showall[OUT_SIZE][OUT_SIZE];
    for (int i = 1; i <= IN_SIZE; i++){
        for (int j = 1; j <= IN_SIZE; j++){
            showall[i][j] = 1;
        }
    }
    imprimir(tablero, showall);
    return 0;
}

