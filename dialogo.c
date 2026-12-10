#include "dialogo.h"
#include "rostro.h"
#include <stdlib.h>

static struct nododialogo *raiz = NULL;
static struct nododialogo *actual = NULL;

static struct nododialogo *crearnodo(const char *pregunta, const char *a, const char *b,
                                     int expresion, int efecto,
                                     struct nododialogo *izq, struct nododialogo *der) {
    struct nododialogo *n = malloc(sizeof *n);
    n->pregunta = pregunta;
    n->opcionA = a;
    n->opcionB = b;
    n->expresion = expresion;
    n->efecto = efecto;
    n->izq = izq;
    n->der = der;
    return n;
}

static void liberarnodo(struct nododialogo *n) {
    if (!n) return;
    liberarnodo(n->izq);
    liberarnodo(n->der);
    free(n);
}

void liberardialogo(void) {
    liberarnodo(raiz);
    raiz = actual = NULL;
}

void iniciardialogo(void) {
    liberardialogo();

    struct nododialogo *h1 = crearnodo("...Tu luz me quema.\nYa estoy cansado.\n(Empieza con la mitad de vida)",
                                       NULL, NULL, EXP_TRISTE, EFECTO_MITAD_VIDA, NULL, NULL);
    struct nododialogo *h2 = crearnodo("Que debil. Ven, no duraras.",
                                       NULL, NULL, EXP_FELIZ, EFECTO_NINGUNO, NULL, NULL);
    struct nododialogo *h3 = crearnodo("Mientes. Muere!",
                                       NULL, NULL, EXP_ENOJADO, EFECTO_NINGUNO, NULL, NULL);
    struct nododialogo *h4 = crearnodo("Si... asi me gustas.\n(Empiezas con 1 vida menos)",
                                       NULL, NULL, EXP_FELIZ, EFECTO_CASTIGO, NULL, NULL);

    struct nododialogo *n1 = crearnodo("Y si esa luz se apaga?",
                                       "Entonces la encendere de nuevo", "Entonces me rendire",
                                       EXP_TRISTE, EFECTO_NINGUNO, h1, h2);
    struct nododialogo *n2 = crearnodo("Entonces eres igual que yo.",
                                       "Jamas, yo no soy como tu", "...tal vez",
                                       EXP_ENOJADO, EFECTO_NINGUNO, h3, h4);

    raiz = crearnodo("Por que sigues luchando?\nLa oscuridad ya lo devoro todo.",
                     "Porque la luz sigue en mi", "Porque no me queda opcion",
                     EXP_SERIO, EFECTO_NINGUNO, n1, n2);
    actual = raiz;
}

bool actualizardialogo(void) {
    if (!actual) return true;
    if (actual->izq && actual->der) {
        if (IsKeyPressed(KEY_ONE)) actual = actual->izq;
        else if (IsKeyPressed(KEY_TWO)) actual = actual->der;
        return false;
    }
    return IsKeyPressed(KEY_ENTER);
}

int efectodialogo(void) { return actual ? actual->efecto : EFECTO_NINGUNO; }
int expresiondialogo(void) { return actual ? actual->expresion : EXP_SERIO; }

void dibujardialogo(void) {
    if (!actual) return;
    DrawRectangle(8, 108, 240, 80, (Color){ 10, 0, 20, 225 });
    DrawRectangleLines(8, 108, 240, 80, (Color){ 150, 80, 220, 255 });
    DrawText("REY BRUJO", 14, 112, 10, (Color){ 200, 130, 255, 255 });
    DrawText(actual->pregunta, 14, 124, 10, RAYWHITE);

    if (actual->izq && actual->der) {
        DrawText(TextFormat("[1] %s", actual->opcionA), 14, 164, 10, LIGHTGRAY);
        DrawText(TextFormat("[2] %s", actual->opcionB), 14, 176, 10, LIGHTGRAY);
    } else {
        DrawText("[ENTER] Pelear", 14, 176, 10, GOLD);
    }
}