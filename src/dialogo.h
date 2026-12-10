#ifndef DIALOGO_H
#define DIALOGO_H

#include "tipos.h"

enum { EFECTO_NINGUNO, EFECTO_MITAD_VIDA, EFECTO_CASTIGO };

/* ARBOL: cada nodo es una frase del jefe. Hijo izq = opcion 1, hijo der = opcion 2.
   Las hojas son la reaccion final y llevan un efecto sobre la pelea. */
struct nododialogo {
    const char *pregunta;
    const char *opcionA;
    const char *opcionB;
    int expresion;   /* expresion del rostro mientras habla */
    int efecto;      /* solo hojas */
    struct nododialogo *izq, *der;
};

void iniciardialogo(void);
bool actualizardialogo(void);  /* true cuando el dialogo termino */
void dibujardialogo(void);
int efectodialogo(void);
int expresiondialogo(void);
void liberardialogo(void);

#endif