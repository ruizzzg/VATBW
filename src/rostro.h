#ifndef ROSTRO_H
#define ROSTRO_H

#include "tipos.h"

enum expresion { EXP_SERIO, EXP_FELIZ, EXP_TRISTE, EXP_ENOJADO, TOTAL_EXPRESIONES };

bool iniciarrostro(void);   /* carga CSV (assets/) y genera la textura de oscuridad */
bool rostrolisto(void);
const char *rostroerror(void);   /* por que no cargo (para mostrarlo en pantalla) */
void actualizarrostro(float deltaTime, int expresion, Vector2 haciaJugador);
void renderizarrostro(bool mostrararistas);   /* ANTES de BeginTextureMode(pantalla) */
void dibujarrostro(Vector2 centro, float tam);
void liberarrostro(void);

#endif