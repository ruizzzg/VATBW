#include "jugador.h"
#include "mapa.h"
#include "raymath.h"
#include <math.h>
#include "rutas.h"
#include "escena3d.h"


#define SPR_TAM 24
#define SPR_FRAMES 4
static Texture2D spritevism;
static bool haysprite = false;

void cargarspritesjugador(void) {
    const char *ruta = buscarasset("vism.png");
    if (!ruta) { TraceLog(LOG_WARNING, "VISM: no encuentro vism.png, uso cuadro blanco"); return; }
    spritevism = LoadTexture(ruta);
    if (spritevism.id == 0) return;
    SetTextureFilter(spritevism, TEXTURE_FILTER_POINT);
    haysprite = true;
    TraceLog(LOG_INFO, "VISM: sprite cargado desde %s", ruta);
}

void liberarspritesjugador(void) {
    if (haysprite) UnloadTexture(spritevism);
}

Rectangle actualizarjugador(struct jugador *vism, float deltaTime) {
    bool quiereescudo = IsKeyDown(KEY_LEFT_SHIFT);
    vism->escudo = quiereescudo && vism->escudouso < 1.0f;
    if (vism->escudo) vism->escudouso += 0.3f * deltaTime;         /* se gasta al sostenerlo */
    else if (!quiereescudo) vism->escudouso -= 0.5f * deltaTime;   /* se recarga al soltar */
    vism->escudouso = Clamp(vism->escudouso, 0.0f, 1.0f);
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
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && vism->tiempoataque <= 0.0f) {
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
        Rectangle dst = { vism.posicion.x + 6.0f - SPR_TAM / 2.0f, vism.posicion.y + 13.0f - SPR_TAM, SPR_TAM, SPR_TAM };
        DrawTexturePro(spritevism, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
    } else {
        DrawRectangle((int)vism.posicion.x, (int)vism.posicion.y, 12, 12, WHITE);
    }

    if (vism.escudo) {
        // Escudo de luz que genera el hada
        float pulso = 1.0f + 0.1f * sinf((float)GetTime() * 10.0f);
        DrawCircleV((Vector2){ vism.posicion.x + 6.0f, vism.posicion.y + 1.0f }, 15.0f * pulso, (Color){ 150, 200, 255, 70 });
        DrawCircleLines((int)vism.posicion.x + 6, (int)vism.posicion.y + 1, 15.0f * pulso, (Color){ 200, 230, 255, 255 });
    }
    if (vism.tiempoataque > 0.0f) {
        DrawRectangleRec(hitboxespada, (Color){ 135, 206, 235, 90 });
    }
}

void dibujarhud(struct jugador vism, int salaActual) {
    // HUD de vida y sala
    for (int i = 0; i < vism.vidaMax; i++) {
        if (i < vism.vida) DrawRectangle(8 + i * 14, 8, 10, 10, RED);
        else DrawRectangleLines(8 + i * 14, 8, 10, 10, MAROON);
    }
    DrawText(TextFormat("Sala: %d/4", salaActual + 1), 190, 8, 10, LIGHTGRAY);
    DrawRectangle(8, 22, 40, 3, (Color){ 40, 40, 70, 255 });
    DrawRectangle(8, 22, (int)(40 * (1.0f - vism.escudouso)), 3, SKYBLUE);
}

// Version oscura de Vism para el minijefe (mismo sprite, tinte oscuro, ojitos blancos)
void dibujarvismoscuro(Vector2 posicion, Vector2 dirmirada) {
    if (haysprite) {
        int fila;
        if (fabsf(dirmirada.y) >= fabsf(dirmirada.x)) fila = (dirmirada.y < 0) ? 3 : 0;
        else fila = (dirmirada.x < 0) ? 1 : 2;
        int frame = ((int)(GetTime() * 8.0)) % SPR_FRAMES;
        Rectangle src = { (float)(frame * SPR_TAM), (float)(fila * SPR_TAM), SPR_TAM, SPR_TAM };
        Rectangle dst = { posicion.x, posicion.y, SPR_TAM, SPR_TAM };
        DrawTexturePro(spritevism, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, (Color){ 60, 35, 90, 255 });

        // Ojitos blancos (no se ven de espaldas)
        int ojoy = (int)posicion.y + 9;
        if (fila == 0) {            // de frente
            DrawRectangle((int)posicion.x + 8, ojoy, 3, 3, WHITE);
            DrawRectangle((int)posicion.x + 14, ojoy, 3, 3, WHITE);
        } else if (fila == 1) {     // mirando a la izquierda
            DrawRectangle((int)posicion.x + 5, ojoy, 3, 3, WHITE);
            DrawRectangle((int)posicion.x + 10, ojoy, 3, 3, WHITE);
        } else if (fila == 2) {     // mirando a la derecha
            DrawRectangle((int)posicion.x + 11, ojoy, 3, 3, WHITE);
            DrawRectangle((int)posicion.x + 16, ojoy, 3, 3, WHITE);
        } else {
            // fila 3: de espaldas, no se dibujan ojos
        }
    } else {
        DrawRectangle((int)posicion.x, (int)posicion.y, 24, 24, (Color){ 40, 0, 60, 255 });
        DrawRectangle((int)posicion.x + 6, (int)posicion.y + 9, 3, 3, WHITE);
        DrawRectangle((int)posicion.x + 15, (int)posicion.y + 9, 3, 3, WHITE);
    }
}

void dibujarjugador3d(Camera3D cam, struct jugador vism, Rectangle hitboxespada) {
    Vector3 pos = a3d((Vector2){ vism.posicion.x + 6.0f, vism.posicion.y + 6.0f }, 10.0f);
    if (haysprite) {
        int fila;
        if (fabsf(vism.dirmirada.y) >= fabsf(vism.dirmirada.x)) fila = (vism.dirmirada.y < 0) ? 3 : 0;
        else fila = (vism.dirmirada.x < 0) ? 1 : 2;
        bool mov = IsKeyDown(KEY_W) || IsKeyDown(KEY_A) || IsKeyDown(KEY_S) || IsKeyDown(KEY_D);
        int frame = mov ? ((int)(GetTime() * 8.0)) % SPR_FRAMES : 0;
        Rectangle src = { (float)(frame * SPR_TAM), (float)(fila * SPR_TAM), SPR_TAM, SPR_TAM };
        DrawBillboardRec(cam, spritevism, src, pos, (Vector2){ 24.0f, 24.0f }, WHITE);
    } else {
        DrawCube(pos, 12.0f, 12.0f, 12.0f, WHITE);
    }
    if (vism.escudo) DrawSphere(pos, 15.0f, (Color){ 150, 200, 255, 70 });
    if (vism.tiempoataque > 0.0f) {
        DrawCube((Vector3){ hitboxespada.x + 12.0f, 5.0f, hitboxespada.y + 12.0f }, 24.0f, 6.0f, 24.0f, (Color){ 135, 206, 235, 110 });
    }
}