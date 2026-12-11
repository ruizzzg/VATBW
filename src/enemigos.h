#ifndef ENEMIGOS_H
#define ENEMIGOS_H

#include "tipos.h"

extern struct enemigo enemigo[MAXENEMIGOS];
extern struct proyectil proyectil[MAXPROYECTILES];

void reiniciarenemigos(void);
void generarenemigossala(int sala);
void aparecerenemigos(int sala, int vivos, Vector2 posJugador, float deltaTime);
int actualizarenemigos(struct jugador *vism, Rectangle hitboxespada, float deltaTime);
void actualizarproyectiles(struct jugador *vism, float deltaTime);
void dibujarenemigos(Vector2 posJugador);
void dibujarenemigos3d(void);

#endif