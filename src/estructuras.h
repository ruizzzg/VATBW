#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#include "tipos.h"

/* ---------- PILA: estados del juego (Menu -> Juego -> Pausa ...) ---------- */
enum estadojuego {
    ESTADO_MENU, ESTADO_CINEMATICA, ESTADO_JUEGO,
    ESTADO_PAUSA, ESTADO_DIALOGO, ESTADO_DERROTA, ESTADO_VICTORIA
};

struct nodoestado {
    int estado;
    struct nodoestado *sig;
};

void pilapush(int estado);
int pilapop(void);
int pilatope(void);
void pilavaciar(void);

/* ---------- COLA: eventos/subtitulos pendientes ---------- */
struct evento {
    char texto[64];
    float duracion;
    struct evento *sig;
};

void colaencolar(const char *texto, float duracion);
const char *colatexto(void);          /* texto del evento en curso o NULL */
void colaactualizar(float deltaTime); /* avanza el reloj y desencola */
void colavaciar(void);

/* ---------- LISTA: items que sueltan los enemigos ---------- */
#define ITEM_VIDA 0

struct item {
    Vector2 posicion;
    int tipo;
    struct item *sig;
};

void listaagregaritem(Vector2 pos, int tipo);
int listarecogeritems(Rectangle cajajugador, struct jugador *vism);
void listadibujaritems(void);
void listavaciaritems(void);
void listadibujaritems3d(void);

#endif