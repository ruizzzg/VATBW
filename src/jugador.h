#ifndef JUGADOR_H
#define JUGADOR_H

#include "tipos.h"

Rectangle actualizarjugador(struct jugador *vism, float deltaTime);
void dibujarjugador(struct jugador vism, Rectangle hitboxespada, int salaActual);
void dibujarhud(struct jugador vism, int salaActual);
void cargarspritesjugador(void);
void liberarspritesjugador(void);
void dibujarvismoscuro(Vector2 posicion, Vector2 dirmirada);
void dibujarjugador3d(Camera3D cam, struct jugador vism, Rectangle hitboxespada);

#endif