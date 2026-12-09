#include "hada.h"
#include "mapa.h"
#include <math.h>

void actualizarhada(struct hada *hada, struct jugador vism) {
    float centrox = vism.posicion.x + 6.0f;
    float centroy = vism.posicion.y + 6.0f;
    float t = (float)GetTime();

    hada->posicion.x = centrox + hada->radio * cosf(t * hada->velocidad);
    hada->posicion.y = centroy + hada->radio * sinf(t * hada->velocidad);

    if (IsKeyPressed(KEY_E)) {
        iluminarsala(vism.posicion);
    }
}

void dibujarhada(struct hada hada) {
    DrawCircle((int)hada.posicion.x, (int)hada.posicion.y, 2.0f, YELLOW);
}