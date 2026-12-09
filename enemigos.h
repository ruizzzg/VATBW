#ifndef ENEMIGOS_H
#define ENEMIGOS_H

#include "tipos.h"

extern struct enemigo enemigo[MAXENEMIGOS];
extern struct proyectil proyectil[MAXPROYECTILES];

void reiniciarenemigos(void);
void generarenemigossala(int sala);
int actualizarenemigos(struct jugador *vism, Rectangle hitboxespada, float deltaTime);
void actualizarproyectiles(struct jugador *vism, float deltaTime);
void dibujarenemigos(void);

#endif