#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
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

int plaza_ocupada(vehiculo_t plaza){
    return strcmp(plaza.matricula, "") != 0;
}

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
    for (int i=0; i<N_PLAZAS; i++){
        // alternativa: mirar la longitud de la cadena
        // if(strlen(pk[i].matricula) > 0)
        if (plaza_ocupada(pk[i])){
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

int plaza(){
    // genera un número aleatorio con distribución normal
    // media 50, desviación 20 usando el método de Box-Muller
    // x + 1.0 / (RAND_MAX + 2.0) para evitar log(0)
    int plaza;
    do{
        float u1 = (rand() + 1.0) / (RAND_MAX + 2.0);
        float u2 = (rand() + 1.0) / (RAND_MAX + 2.0);
        float z = sqrt(-2.0 * log(u1)) * cos(2.0 * M_PI * u2);
        plaza = (int)(z * 20 + 50);
    } while (plaza < 0 || plaza >= N_PLAZAS);
    return plaza;
}

void simula_llegadas(vehiculo_t pk[], int n){
    int pz;
    for (int i=0; i<n; i++){
        // obtiene una plaza válida para el coche que llega
        do{
            pz = plaza();
        } while (plaza_ocupada(pk[pz]));
        // rellena la plaza con los datos del coche
        genera_matricula(pk[pz].matricula);
        genera_hora(&pk[pz].entrada.h, &pk[pz].entrada.m);
        pk[pz].tipo = genera_tipo();
    }
}

int buscar_plaza(vehiculo_t pk[], char mat[]){
    for (int i=0; i<N_PLAZAS; i++){
        if (strcmp(pk[i].matricula, mat) == 0) return i;
    }
    return -1;
}   

void simula_salidas(vehiculo_t pk[], int n){
    char mat[8];
    for (int i=0; i<n; i++){
        // obtiene una plaza ocupada para el coche que sale
        obtener_matricula_salida(mat);
        if (strcmp(mat, "") != 0){
            // busca la plaza del coche que sale
            int pz = buscar_plaza(pk, mat);
            if (pz != -1){
                printf( "-> %02d %s\n", pz, pk[pz].matricula);
                // vaciar la plaza -> poner matricula a ""
                strcpy(pk[pz].matricula, "");
            }   
        }
    }
}

int main(){
    srand(time(NULL));
    vehiculo_t parking[N_PLAZAS];
    inicializar(parking);
    simula_llegadas(parking, 50);
    imprimir(parking);
    simula_salidas(parking, 20);
    imprimir(parking);
    return 0;
}