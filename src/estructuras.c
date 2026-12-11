#include "estructuras.h"
#include <stdlib.h>
#include <string.h>

/* ===== PILA ===== */
static struct nodoestado *tope = NULL;

void pilapush(int estado) {
    struct nodoestado *n = malloc(sizeof *n);
    if (!n) return;
    n->estado = estado;
    n->sig = tope;
    tope = n;
}

int pilapop(void) {
    if (!tope) return ESTADO_MENU;
    struct nodoestado *n = tope;
    int e = n->estado;
    tope = n->sig;
    free(n);
    return e;
}

int pilatope(void) {
    return tope ? tope->estado : ESTADO_MENU;
}

void pilavaciar(void) {
    while (tope) pilapop();
}

/* ===== COLA ===== */
static struct evento *frente = NULL;
static struct evento *ultimo = NULL;
static float tiempoevento = 0.0f;

void colaencolar(const char *texto, float duracion) {
    struct evento *n = malloc(sizeof *n);
    if (!n) return;
    strncpy(n->texto, texto, sizeof(n->texto) - 1);
    n->texto[sizeof(n->texto) - 1] = '\0';
    n->duracion = duracion;
    n->sig = NULL;
    if (ultimo) ultimo->sig = n; else frente = n;
    ultimo = n;
}

const char *colatexto(void) {
    return frente ? frente->texto : NULL;
}

void colaactualizar(float deltaTime) {
    if (!frente) return;
    tiempoevento += deltaTime;
    if (tiempoevento >= frente->duracion) {
        struct evento *viejo = frente;
        frente = frente->sig;
        if (!frente) ultimo = NULL;
        free(viejo);
        tiempoevento = 0.0f;
    }
}

void colavaciar(void) {
    while (frente) {
        struct evento *viejo = frente;
        frente = frente->sig;
        free(viejo);
    }
    ultimo = NULL;
    tiempoevento = 0.0f;
}

/* ===== LISTA ===== */
static struct item *items = NULL;

void listaagregaritem(Vector2 pos, int tipo) {
    struct item *n = malloc(sizeof *n);
    if (!n) return;
    n->posicion = pos;
    n->tipo = tipo;
    n->sig = items;
    items = n;
}

int listarecogeritems(Rectangle cajajugador, struct jugador *vism) {
    int recogidos = 0;
    struct item **p = &items;
    while (*p) {
        Rectangle cajaitem = { (*p)->posicion.x, (*p)->posicion.y, 8.0f, 8.0f };
        if (CheckCollisionRecs(cajajugador, cajaitem)) {
            struct item *borrar = *p;
            *p = borrar->sig;
            if (borrar->tipo == ITEM_VIDA && vism->vida < vism->vidaMax) vism->vida++;
            free(borrar);
            recogidos++;
        } else {
            p = &(*p)->sig;
        }
    }
    return recogidos;
}

void listadibujaritems(void) {
    for (struct item *i = items; i; i = i->sig) {
        DrawCircle((int)i->posicion.x + 4, (int)i->posicion.y + 4, 5.0f, (Color){ 255, 230, 140, 60 });
        DrawCircle((int)i->posicion.x + 4, (int)i->posicion.y + 4, 3.0f, (Color){ 255, 230, 140, 255 });
    }
}

void listavaciaritems(void) {
    while (items) {
        struct item *viejo = items;
        items = items->sig;
        free(viejo);
    }
}

void listadibujaritems3d(void) {
    for (struct item *i = items; i; i = i->sig) {
        DrawSphere((Vector3){ i->posicion.x + 4.0f, 5.0f, i->posicion.y + 4.0f }, 3.0f, (Color){ 255, 230, 140, 255 });
    }
}