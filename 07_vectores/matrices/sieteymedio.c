#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum palo {OROS, COPAS, ESPADAS, BASTOS};

struct carta{
    int num;
    int palo;
};
typedef struct carta carta;

void imprime(carta c){
    // tambien
    // char *nombrepalo = {'O', 'C', 'E', 'B'};
    char *nombrepalo="OCEB";
    // espacio en blanco inicial porque el 0 no se usa como numero de carta
    char *nombrenum =" A234567JQK";
    printf("%c%c ", nombrenum[c.num], nombrepalo[c.palo]);
    // alternativa usando switch
}

int main(){
    carta baraja[40];
    srand(time(NULL));

    // rellena el vector con las cartas ordenadas
    for (int p = OROS; p <= BASTOS; p++){
        for (int n = 0; n < 10; n++){
            int idx = p * 10 + n;
            // n+1 para que el numero empiece en 1 (as)
            baraja[idx] = (carta){n+1,p};
        }
    }

    // alternativa para rellenar con un solo bucle
    for (int i = 0; i < 40; i++){
        baraja[i].palo = i / 10; // como horas
        baraja[i].num = i % 10 + 1; // como minutos (+1 para empezar en 1)
    }
        
    // muestra la baraja ordenada
    for (int i = 0; i < 40; i++)
        imprime(baraja[i]);
    printf("\n");

    // barajas (yates)
    for (int i = 39; i >= 0; i--){
        int pos = rand() % (i+1);
        carta aux;
        aux = baraja[i];
        baraja[i] = baraja[pos];
        baraja[pos] = aux;
    }

    // uestra la baraja desordenada
    for (int i = 0; i < 40; i++)
        imprime(baraja[i]);
    printf("\n");
    return 0;

}