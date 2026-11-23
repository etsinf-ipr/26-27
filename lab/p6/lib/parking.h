#ifndef _PARKING_H_
#define _PARKING_H_

// Funciones generadoras
void genera_matricula(char m[]);
void genera_hora(int *h, int *m);
char genera_tipo(void);

// Función de simulación de salida
void obtener_matricula_salida(char mat_salida[]);

#endif