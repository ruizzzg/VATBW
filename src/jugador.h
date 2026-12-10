#ifndef JUGADOR_H
#define JUGADOR_H

#include "tipos.h"

Rectangle actualizarjugador(struct jugador *vism, float deltaTime);
void dibujarjugador(struct jugador vism, Rectangle hitboxespada, int salaActual);

#endif