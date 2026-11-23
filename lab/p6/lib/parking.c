#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parking.h"

#define MAX_COCHES 100

// estructuras para almacenar las matrículas generadas
static char matriculas_generadas[MAX_COCHES][8];
static int num_matriculas_generadas = 0;

// Genera una matricula aleatoria 9999AAA 
void genera_matricula(char m[]) {
    // Letras posibles para la matrícula (sin vocales)
    char letras[] = "BCDFGHJKLMNPQRSTVWXYZ"; 
    // genera 4 numeros 0-9
    for (int i = 0; i < 4; i++)
        m[i] = '0' + (rand() % 10); 
    // genera 3 letras A-Z
    int num_letras = strlen(letras);
    for (int i = 4; i < 7; i++){
        // elige una posición aleatoria en el array de letras
        int idx = rand() % num_letras;
        // inserta en la matricula la letra elegida
        m[i] = letras[idx]; 
    }
    m[7] = '\0'; // Terminar la cadena
    // Almacena la matrícula generada en el array de matrículas
    if (num_matriculas_generadas < MAX_COCHES) {
        strcpy(matriculas_generadas[num_matriculas_generadas], m);
        num_matriculas_generadas++;
    }
}

// Genera una hora entre 7:00 y 21:59
void genera_hora(int *h, int *m) {
    // Genera una hora aleatoria entre 7 y 21
    *h = rand() % (21 + 1 - 7) + 7; 
    // Genera un minuto aleatorio entre 0 y 59
    *m = rand() % 60; 
}   


// Genera el tipo (R=residente, V=visitante) del vehiculo
char genera_tipo() {
    // 30% residentes (R), 70% visitantes (V)
    float prob = (float)rand() / RAND_MAX;
    return (prob < 0.3) ? 'R' : 'V';
}


// Obtiene una matrícula de salida aleatoria de las generadas
void obtener_matricula_salida(char mat_salida[]) {
    if (num_matriculas_generadas == 0) {
        strcpy(mat_salida, "");
        return;
    }
    
    // Elegir una al azar
    int idx = rand() % num_matriculas_generadas;
    strcpy(mat_salida, matriculas_generadas[idx]);
    
    // Swap con la última y decrementar (eliminación en O(1))
    if(idx < num_matriculas_generadas - 1)
        strcpy(matriculas_generadas[idx], matriculas_generadas[num_matriculas_generadas - 1]);
    num_matriculas_generadas--;
}