#ifndef MAPA_H
#define MAPA_H

#include "tipos.h"

extern int mapaActual[FILAS][COLUMNAS];
extern float luzsala[FILAS][COLUMNAS];

void cargarsala(int sala);
void iluminarsala(Vector2 posJugador);
bool salapurificada(int *limpias, int *total);
bool haycolisionmuro(Rectangle caja);
bool revisarpuertas(int enemigosVivos, Rectangle cajaJugador);
void dibujarmapa(void);

#endif