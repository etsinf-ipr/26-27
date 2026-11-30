#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>


#define NCOLORES 4
#define NFICHAS  4
#define NJUGADAS 10

enum colores {ROJO, AZUL, VERDE, AMARILLO, NARANJA, MORADO};
/* equivalente a 
#define ROJO 0
#define AZUL 1
...
#define MORADO 5
*/

// seleccionar un codigo de 4 colores al azar (con repeticiones)
void elegir_rep(int cod[]){
    for (int i = 0; i < NFICHAS; i++)
        cod[i] = rand() % NCOLORES;
}

// recore el vector buscando el elemento 'color'
bool no_repetido(int cod[], int color){
    for (int i = 0; i < NFICHAS; i++)
        if (cod[i] == color) return false; 
    return true;
}

// seleccionar un codigo de 4 colores al azar (sin repeticiones)
void elegir_norep(int cod[]){
    int color;
    for (int i = 0; i < NFICHAS; i++){
        do{
            color = rand() % NCOLORES;
        } while (no_repetido(cod, color));
        cod[i] = color;
    }
}

// seleccionar un codigo de 4 colores al azar (sin repeticiones)
void elegir_norep_marca(int cod[]){
    // vector de marcas usado(1) /no usado(0)
    int usado[NCOLORES] = {0};
    int color;
    for (int i = 0; i < NFICHAS; i++){
        do{
            color = rand() % NCOLORES;
        } while( usado[color] == 1);
        cod[i] = color;
        usado[color] = 1;
    }
}

// desordena sando el algoritmo de yates
void desordenar(int v[]){
    for(int i = NCOLORES; i >= 1; i--){
        int j = rand() % NCOLORES;
        int aux = v[i];
        v[i] = v[j];
        v[j] = aux;
    }
}

// seleccionar un codigo de 4 colores al azar (sin repeticiones, desordenando)
void elegir_yates(int cod[]){
    int colores[] = {ROJO, AZUL, VERDE, AMARILLO, NARANJA, MORADO};
    desordenar(colores);
    for (int i = 0; i < NFICHAS; i++)
        cod[i] = colores[i];
}

// pendiente (así para que pueda compilar)
void jugada(){
    return;
}

// pendiente (así para que pueda compilar)
void calcular_pistas(){
    return;
}

// pendiente (así para que pueda compilar)
void mostrar_tablero(){
    return;
}

void mostrar_codigo(int cod[]){
    // es el mimso tipo que argv
    char *color[] = {"ROJO", "AZUL", "VERDE", "AMARILLO", "NARANJA", "MORADO"};
    printf(" Codigo: ");
    for (int i = 0; i < NFICHAS; i++){
        int idx = cod[i];
        printf("%s ", color[idx]);
        // se èude hacer en un paso
        //         printf("%s ", color[cod[i]]);
    }
    printf("\n");
}

int main(){
    int codigo[NFICHAS];
    int solucion[NFICHAS][NJUGADAS];
    int pistas[NFICHAS][NJUGADAS];

    int intentos = NJUGADAS;
    int encontrada = 1; // para que salga a la primera (cambiar luego)
    // opcion 1: buscar en el vector si ya está ese color
    elegir_rep(codigo);
    // opcion 2: usar en vector de marcas
    // elegir_norep_marcas(codigo);
    // opcion 3: desordenar y elegir lo 4 primeros
    // elegir_yates(codigo);
    mostrar_codigo(codigo);
    do{
        jugada();
        calcular_pistas();
        mostrar_tablero();
        intentos--;
    }while(intentos > 0 && !encontrada);

}