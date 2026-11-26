#include <stdio.h>

#define NCOLORES 4
#define NJUGADAS 10

int main(){
    int jugada[4];
    int solucion[4][NJUGADAS];
    int pistas[4][NJUGADAS];

    int intentos = NJUGADAS;
    elegir();
    do{
        jugada();
        dar_pistas();
        intentos--;
    }while(intentos > 0 && !encontrada);

}