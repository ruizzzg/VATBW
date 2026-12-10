#ifndef LUCES_H
#define LUCES_H

#include "tipos.h"

void iniciarluces(void);
/* Llamar ANTES de BeginTextureMode(pantalla): arma el mapa de luz */
void prepararluces(struct jugador vism, struct hada hada, int salaActual);
/* Llamar DENTRO de pantalla, despues de EndMode2D y antes del HUD */
void aplicarluces(void);
void liberarluces(void);

#endif