#include "hada.h"
#include "mapa.h"
#include <math.h>
#include "raymath.h"

static float tiempopurificar = 0.0f;

void actualizarhada(struct hada *hada, struct jugador vism) {
    float centrox = vism.posicion.x + 6.0f;
    float centroy = vism.posicion.y + 6.0f;
    float t = (float)GetTime();

    Vector2 objetivo;
    if (vism.escudo) {
        objetivo = (Vector2){ centrox, centroy - 22.0f };   // el hada se posa sobre el jugador
    } else {
        objetivo = (Vector2){ centrox + hada->radio * cosf(t * hada->velocidad),
                              centroy + hada->radio * sinf(t * hada->velocidad) };
    }
    hada->posicion = Vector2Lerp(hada->posicion, objetivo, 1.0f - expf(-14.0f * GetFrameTime()));

    if (tiempopurificar > 0.0f) tiempopurificar -= GetFrameTime();
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && tiempopurificar <= 0.0f) {
        tiempopurificar = 0.5f;
        iluminarsala(vism.posicion);
    }
}

void dibujarhada(struct hada hada) {
    DrawCircle((int)hada.posicion.x, (int)hada.posicion.y, 2.0f, YELLOW);
}

void dibujarhada3d(struct hada hada) {
    DrawSphere((Vector3){ hada.posicion.x, 16.0f, hada.posicion.y }, 2.0f, YELLOW);
}