#include <stdio.h>
#include <string.h>
#include "parking.h"

#define N_PLAZAS 100

struct hora{ 
    int h, m; 
};
typedef struct hora hora_t;
struct vehiculo{ 
    char matricula[8];
    char tipo;
    hora_t entrada, salida; 
};
typedef struct vehiculo vehiculo_t;

void inicializar(vehiculo_t pk[]){
    for(int i=0; i<N_PLAZAS; i++){
        strcpy(pk[i].matricula, "");
        // alternativa: ponemos \0 a mano en el primer elemento -> cadena vacia
        //pk[i].matricula[0] = '\0';
    }
}

void imprimir(vehiculo_t pk[]){
    int libres = 0;
    int ocupadas = 0;
    for(int i=0; i<N_PLAZAS; i++){
        // alternativa: mirar la longitud de la cadena
        // if(strlen(pk[i].matricula) > 0)
        if(strcmp(pk[i].matricula, "") != 0){
            printf("%02d: %s - %c - %02d:%02d\n", 
                   i, pk[i].matricula, pk[i].tipo, 
                   pk[i].entrada.h, pk[i].entrada.m);
            ocupadas++;
        } else {
            libres++;
        }
    }
    printf("Libres: %d, Ocupadas: %d\n", libres, ocupadas);
}


int main(){
    vehiculo_t parking[N_PLAZAS];
    inicializar(parking);
    strcpy(parking[5].matricula, "1234ABC");
    parking[5].tipo = 'V';
    parking[5].entrada.h = 10;
    parking[5].entrada.m = 30;
    // alternativo
    // parking[5].entrada = (hora_t){10, 30};
    imprimir(parking);
    return 0;
}