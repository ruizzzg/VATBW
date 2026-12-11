#ifndef TIPOS_H
#define TIPOS_H

#include "raylib.h"
#include <stdbool.h>

#define ANCHO 256
#define ALTO 224
#define BLOQUE 16
#define FILAS 14
#define COLUMNAS 16
#define MAXPROYECTILES 20
#define MAXENEMIGOS 10
#define OFFY 32

struct jugador {
    Vector2 posicion;
    Vector2 dirmirada;
    float velocidad;
    int vida;
    int vidaMax;
    float tiempoataque;
    bool escudo;
    float tiempoescudo;
    float escudouso;   /* 0 = escudo lleno, 1 = agotado */
};

struct hada {
    Vector2 posicion;
    float radio;
    float velocidad;
};

struct enemigo {
    Vector2 posicion;
    int vida;
    float velocidad;
    bool activo;
    int tipo;
    float tiempoproyectil;
    bool escudo;
    float tiempogolpe;
    float tiempomaldicion;
};

struct proyectil {
    Vector2 posicion;
    Vector2 velocidad;
    float tiempoproyectil;
    bool activo;
};

#endif