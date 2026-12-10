#include "raylib.h"
#include "tipos.h"
#include "mapa.h"
#include "jugador.h"
#include "hada.h"
#include "enemigos.h"

int main(void) {
    InitWindow(ANCHO * 3, (ALTO - OFFY) * 3, "Vism and The Black World");
    SetTargetFPS(60);

    RenderTexture2D pantalla = LoadRenderTexture(ANCHO, (ALTO - OFFY));
    SetTextureFilter(pantalla.texture, TEXTURE_FILTER_POINT);

    Camera2D camara = { 0 };
    camara.target = (Vector2){ 0.0f, (float)OFFY };
    camara.zoom = 1.0f;
    struct jugador vism = { {120.0f, 180.0f}, {0.0f, 1.0f}, 100.0f, 3, 3, 0.0f, false, 0.0f };
    struct hada hada = { {120.0f, 180.0f}, 14.0f, 4.0f };

    int salaActual = 0;
    bool victoria = false;
    cargarsala(salaActual);

    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();

        // 1. Lógica de cada módulo
        Rectangle hitboxespada = actualizarjugador(&vism, deltaTime);
        actualizarhada(&hada, vism);
        int vivos = actualizarenemigos(&vism, hitboxespada, deltaTime);
        actualizarproyectiles(&vism, deltaTime);

        int limpias, total;
        bool purificada = salapurificada(&limpias, &total);

        // Si no purificas toda la sala, siguen apareciendo enemigos
        if (!purificada) {
            aparecerenemigos(salaActual, vivos, vism.posicion, deltaTime);
        }

        // La puerta solo abre con 0 enemigos y la sala 100% purificada
        int pendientes = purificada ? vivos : 1;
        if (vivos == 0 && purificada && salaActual == 3) victoria = true;

        Rectangle cajavism = { vism.posicion.x, vism.posicion.y, 12.0f, 12.0f };
        if (revisarpuertas(pendientes, cajavism)) {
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
            BeginMode2D(camara);
            dibujarmapa();
            dibujarenemigos();
            dibujarjugador(vism, hitboxespada, salaActual);
            dibujarhada(hada);
            DrawText(TextFormat("Pureza: %d%%", (total > 0) ? limpias * 100 / total : 0), 90, 8 + OFFY, 10, LIGHTGRAY);
            if (victoria) DrawText("VICTORIA", 90, 90 + OFFY, 20, GOLD);
            EndMode2D();
        EndTextureMode();

        BeginDrawing();
            DrawTexturePro(
                pantalla.texture,
                (Rectangle){ 0.0f, 0.0f, (float)ANCHO, -(float)(ALTO - OFFY) },
                (Rectangle){ 0.0f, 0.0f, (float)(ANCHO * 3), (float)((ALTO - OFFY) * 3) },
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