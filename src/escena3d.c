#include "escena3d.h"
#include "mapa.h"
#include "raymath.h"

// Posicion 2D del juego -> posicion 3D (y del juego pasa a ser z)
Vector3 a3d(Vector2 p, float altura) {
    return (Vector3){ p.x, altura, p.y };
}

void actualizarcamara3d(Camera3D *cam, Vector2 posJugador, bool ortografica) {
    float cx = Clamp(posJugador.x + 6.0f, 90.0f, 166.0f);
    float cz = Clamp(posJugador.y + 6.0f, 110.0f, 150.0f);
    cam->target = (Vector3){ cx, 0.0f, cz };
    cam->position = (Vector3){ cx, 130.0f, cz + 100.0f };
    cam->up = (Vector3){ 0.0f, 1.0f, 0.0f };
    if (ortografica) {
        cam->projection = CAMERA_ORTHOGRAPHIC;
        cam->fovy = 150.0f;
    } else {
        cam->projection = CAMERA_PERSPECTIVE;
        cam->fovy = 50.0f;
    }
}

// Mismo mapa de siempre, pero con cubos en vez de rectangulos
void dibujarmapa3d(void) {
    for (int i = 2; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            float x = j * BLOQUE + 8.0f;
            float z = i * BLOQUE + 8.0f;
            int t = mapaActual[i][j];
            if (t == 1) {
                DrawCube((Vector3){ x, 10.0f, z }, BLOQUE, 20.0f, BLOQUE, DARKGRAY);
            } else if (t == 2) {
                DrawCube((Vector3){ x, 10.0f, z }, BLOQUE, 20.0f, BLOQUE, MAROON);
            } else {
                Color c = (t == 3) ? LIME : ColorLerp((Color){ 45, 45, 60, 255 }, (Color){ 90, 170, 110, 255 }, luzsala[i][j]);
                DrawCube((Vector3){ x, -2.0f, z }, BLOQUE, 4.0f, BLOQUE, c);
            }
        }
    }
}   