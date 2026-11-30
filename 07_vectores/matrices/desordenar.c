/*
    Ejemplo del algoritmo de Yates para desordenar vectores
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// intercambia dos números (para cambiar dos poiciones del vector)
void swap(int *a, int *b){
    int aux;
    aux = *a;
    *a = *b;
    *b = aux;
}

// rellena un vector con numeros conscutivos
void rellenar(int v[]){
    for (int i = 0; i < 20; i++)
        v[i] = i;
}


void mostrar(int v[]){
    for (int i = 0; i < 20; i++){
        printf("%d ", v[i]);
    }
    printf("\n");
}

// desordena el vector usando Yates
void desordenar(int v[]){
    // el primero realmente ya no se baraja
    for (int i = 19; i >= 1; i--){
        int j = rand() % (i+1);
        swap(&v[i], &v[j]);
        printf("(%d, %d): ", j, i);
        mostrar(v);
    }
}

int main(){
    int v[20];

    rellenar(v);
    mostrar(v);
    desordenar(v);
    mostrar(v);
    return 0;
}