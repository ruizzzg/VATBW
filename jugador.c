#include "jugador.h"
#include "mapa.h"
#include "raymath.h"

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
    DrawRectangle((int)vism.posicion.x, (int)vism.posicion.y, 12, 12, WHITE);

    if (vism.escudo) {
        DrawRectangleLines((int)vism.posicion.x - 1, (int)vism.posicion.y - 1, 14, 14, BLUE);
    }
    if (vism.tiempoataque > 0.0f) {
        DrawRectangleRec(hitboxespada, SKYBLUE);
    }

    // HUD de vida y sala
    for (int i = 0; i < vism.vida; i++) {
        DrawRectangle(8 + i * 14, 8 + OFFY, 10, 10, RED);
    }
    DrawText(TextFormat("Sala: %d/4", salaActual + 1), 190, 8 + OFFY, 10, LIGHTGRAY);
}