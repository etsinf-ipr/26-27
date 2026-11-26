#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NFIL 4
#define NCOL 6


void rellenar(int m[][NCOL]){
    for (int i = 0; i < NFIL; i++){
        for (int j = 0; j < NCOL; j++)
            m[i][j] = rand() % 10;
    }
}

void imprimir(int m[][NCOL]){
    for (int i = 0; i < NFIL; i++){
        for (int j = 0; j < NCOL; j++)
            printf("%d ", m[i][j]);
        printf("\n");
    }
}

int main(void){
    int m[NFIL][NCOL];

    srand(time(NULL));
    rellenar(m);
    imprimir(m);

    return 0;
}