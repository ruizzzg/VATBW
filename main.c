#include "raylib.h"
#include "tipos.h"
#include "mapa.h"
#include "jugador.h"
#include "hada.h"
#include "enemigos.h"

int main(void) {
    InitWindow(ANCHO * 3, ALTO * 3, "Vism and The Black World");
    SetTargetFPS(60);

    RenderTexture2D pantalla = LoadRenderTexture(ANCHO, ALTO);
    SetTextureFilter(pantalla.texture, TEXTURE_FILTER_POINT);

    struct jugador vism = { {120.0f, 180.0f}, {0.0f, 1.0f}, 100.0f, 3, 3, 0.0f, false, 0.0f };
    struct hada hada = { {120.0f, 180.0f}, 14.0f, 4.0f };

    int salaActual = 0;
    cargarsala(salaActual);

    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();

        // 1. Lógica de cada módulo
        Rectangle hitboxespada = actualizarjugador(&vism, deltaTime);
        actualizarhada(&hada, vism);
        int vivos = actualizarenemigos(&vism, hitboxespada, deltaTime);
        actualizarproyectiles(&vism, deltaTime);

        Rectangle cajavism = { vism.posicion.x, vism.posicion.y, 12.0f, 12.0f };
        if (revisarpuertas(vivos, cajavism)) {
            if (salaActual == 2) {
                vism.vidaMax++;
                vism.vida = vism.vidaMax;
            }
            salaActual++;
            if (salaActual < 4) {
                cargarsala(salaActual);
                vism.posicion = (Vector2){ 120.0f, 180.0f };
            }
        }

        // 2. Dibujo de cada módulo
        BeginTextureMode(pantalla);
            ClearBackground(BLACK);
            dibujarmapa();
            dibujarenemigos();
            dibujarjugador(vism, hitboxespada, salaActual);
            dibujarhada(hada);
        EndTextureMode();

        BeginDrawing();
            DrawTexturePro(
                pantalla.texture,
                (Rectangle){ 0.0f, 0.0f, (float)ANCHO, -(float)ALTO },
                (Rectangle){ 0.0f, 0.0f, (float)(ANCHO * 3), (float)(ALTO * 3) },
                (Vector2){ 0.0f, 0.0f },
                0.0f,
                WHITE
            );
        EndDrawing();
    }

    UnloadRenderTexture(pantalla);
    CloseWindow();
    return 0;
}