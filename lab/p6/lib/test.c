#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "parking.h"

struct hora{
    int h;
    int m;
};
typedef struct hora hora_t;

struct vehiculo {
    char matricula[8];
    char tipo; // 'R' para residente, 'V' para visitante
    hora_t entrada;
};
typedef struct vehiculo vehiculo_t;


int main(void) {
    // Inicializar la semilla para que los aleatorios cambien en cada ejecución
    srand(time(NULL));

    printf("=== PRUEBA 1: Generacion de matriculas ===\n");
    for (int i = 0; i < 5; i++) {
        char mat[8];
        genera_matricula(mat);
        printf("Matricula %d: %s\n", i + 1, mat);
    }

    printf("\n=== PRUEBA 2: Generacion de horas ===\n");
    for (int i = 0; i < 5; i++) {
        int h, m;
        genera_hora(&h, &m);
        printf("Hora %d: %02d:%02d\n", i + 1, h, m);
    }

    printf("\n=== PRUEBA 3: Generacion de tipos ===\n");
    int residentes = 0, visitantes = 0;
    for (int i = 0; i < 20; i++) {
        char t = genera_tipo();
        printf("%c ", t);
        if (t == 'R') residentes++;
        else visitantes++;
    }
    printf("\nResidentes: %d, Visitantes: %d (esperado ~30%% / ~70%%)\n", 
           residentes, visitantes);

    printf("\n=== PRUEBA 4: Extraccion de matriculas para salida ===\n");
    // Como genera_matricula ya ha registrado 5 matriculas, las sacamos una a una
    for (int i = 0; i < 6; i++) { // 6 para ver que la ultima devuelve vacio
        char mat_salida[8];
        obtener_matricula_salida(mat_salida);
        if (mat_salida[0] == '\0') {
            printf("Salida %d: (vacio - no quedan matriculas)\n", i + 1);
        } else {
            printf("Salida %d: %s\n", i + 1, mat_salida);
        }
    }

    return 0;
}