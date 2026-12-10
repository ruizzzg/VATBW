#include "jugador.h"
#include "mapa.h"
#include "raymath.h"
#include <math.h>

// Sprite sheet: assets/vism.png, frames de 16x16
// Filas: 0 abajo, 1 izquierda, 2 derecha, 3 arriba. Columnas: 4 frames de caminata
#define SPR_TAM 16
#define SPR_FRAMES 4
static Texture2D spritevism;
static bool haysprite = false;

void cargarspritesjugador(void) {
    if (FileExists("assets/vism.png")) {
        spritevism = LoadTexture("assets/vism.png");
        SetTextureFilter(spritevism, TEXTURE_FILTER_POINT);
        haysprite = true;
    }
}

void liberarspritesjugador(void) {
    if (haysprite) UnloadTexture(spritevism);
}

Rectangle actualizarjugador(struct jugador *vism, float deltaTime) {
    vism->escudo = IsKeyDown(KEY_LEFT_SHIFT);
    float factor = vism->escudo ? 0.5f : 1.0f;

    Vector2 avance = { 0.0f, 0.0f };
    Vector2 dir = { 0.0f, 0.0f };
    if (IsKeyDown(KEY_W)) dir.y -= 1.0f;
    if (IsKeyDown(KEY_S)) dir.y += 1.0f;
    if (IsKeyDown(KEY_A)) dir.x -= 1.0f;
    if (IsKeyDown(KEY_D)) dir.x += 1.0f;

    if (Vector2Length(dir) > 0.0f) {
        dir = Vector2Normalize(dir);
        avance = Vector2Scale(dir, vism->velocidad * factor * deltaTime);
        vism->dirmirada = dir;
    }

    float nextx = vism->posicion.x + avance.x;
    Rectangle cajavismX = { nextx, vism->posicion.y, 12.0f, 12.0f };
    if (!haycolisionmuro(cajavismX)) {
        vism->posicion.x = nextx;
    }

    float nexty = vism->posicion.y + avance.y;
    Rectangle cajavismY = { vism->posicion.x, nexty, 12.0f, 12.0f };
    if (!haycolisionmuro(cajavismY)) {
        vism->posicion.y = nexty;
    }

    if (vism->tiempoescudo > 0.0f) {
        vism->tiempoescudo -= deltaTime;
    }
    if (IsKeyPressed(KEY_SPACE) && vism->tiempoataque <= 0.0f) {
        vism->tiempoataque = 0.25f;
    }

    Rectangle hitboxespada = { 0 };
    if (vism->tiempoataque > 0.0f) {
        vism->tiempoataque -= deltaTime;
        float cx = vism->posicion.x + 6.0f;
        float cy = vism->posicion.y + 6.0f;
        hitboxespada = (Rectangle){ cx + vism->dirmirada.x * 12.0f - 12.0f,
                                    cy + vism->dirmirada.y * 12.0f - 12.0f, 24.0f, 24.0f };
    }

    return hitboxespada;
}

void dibujarjugador(struct jugador vism, Rectangle hitboxespada, int salaActual) {
    if (haysprite) {
        int fila;
        if (fabsf(vism.dirmirada.y) >= fabsf(vism.dirmirada.x)) fila = (vism.dirmirada.y < 0) ? 3 : 0;
        else fila = (vism.dirmirada.x < 0) ? 1 : 2;
        bool mov = IsKeyDown(KEY_W) || IsKeyDown(KEY_A) || IsKeyDown(KEY_S) || IsKeyDown(KEY_D);
        int frame = mov ? ((int)(GetTime() * 8.0)) % SPR_FRAMES : 0;
        Rectangle src = { (float)(frame * SPR_TAM), (float)(fila * SPR_TAM), SPR_TAM, SPR_TAM };
        Rectangle dst = { vism.posicion.x - 2.0f, vism.posicion.y - 4.0f, SPR_TAM, SPR_TAM };
        DrawTexturePro(spritevism, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        DrawRectangle((int)vism.posicion.x, (int)vism.posicion.y, 12, 12, WHITE);
    }

    if (vism.escudo) {
        // Escudo de luz que genera el hada
        float pulso = 1.0f + 0.1f * sinf((float)GetTime() * 10.0f);
        DrawCircleV((Vector2){ vism.posicion.x + 6.0f, vism.posicion.y + 6.0f }, 11.0f * pulso, (Color){ 150, 200, 255, 70 });
        DrawCircleLines((int)vism.posicion.x + 6, (int)vism.posicion.y + 6, 11.0f * pulso, (Color){ 200, 230, 255, 255 });
    }
    if (vism.tiempoataque > 0.0f) {
        DrawRectangleRec(hitboxespada, SKYBLUE);
    }
}

void dibujarhud(struct jugador vism, int salaActual) {
    // HUD de vida y sala
    for (int i = 0; i < vism.vidaMax; i++) {
        if (i < vism.vida) DrawRectangle(8 + i * 14, 8, 10, 10, RED);
        else DrawRectangleLines(8 + i * 14, 8, 10, 10, MAROON);
    }
    DrawText(TextFormat("Sala: %d/4", salaActual + 1), 190, 8, 10, LIGHTGRAY);
}