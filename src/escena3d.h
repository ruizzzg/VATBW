#ifndef ESCENA3D_H
#define ESCENA3D_H

#include "tipos.h"

Vector3 a3d(Vector2 p, float altura);
void actualizarcamara3d(Camera3D *cam, Vector2 posJugador, bool ortografica);
void dibujarmapa3d(void);

#endif