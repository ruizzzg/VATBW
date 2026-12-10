#include "mapa.h"
#include "enemigos.h"
#include "raymath.h"

static const int salas[4][FILAS][COLUMNAS] = {
    // SALA 0: Entrada
    {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    },
    // SALA 1: Emboscada
    {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    },
    // SALA 2: Arena del Minijefe
    {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 2, 2, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    },
    // SALA 3: Salon del Rey Brujo
    {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    }
};

int mapaActual[FILAS][COLUMNAS];
float luzsala[FILAS][COLUMNAS] = {0};

void cargarsala(int sala) {
    for (int i = 0; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            mapaActual[i][j] = salas[sala][i][j];
            luzsala[i][j] = 0.0f;
        }
    }
    reiniciarenemigos();
    generarenemigossala(sala);
}

void iluminarsala(Vector2 posJugador) {
    Vector2 centro = { posJugador.x + 6.0f, posJugador.y + 6.0f };
    for (int i = 2; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            Vector2 centroCelda = { j * BLOQUE + 8.0f, i * BLOQUE + 8.0f };
            if (mapaActual[i][j] == 0 && Vector2Distance(centro, centroCelda) <= 28.0f) {
                luzsala[i][j] = 1.0f;
            }
        }
    }
}

bool salapurificada(int *limpias, int *total) {
    *limpias = 0;
    *total = 0;
    for (int i = 3; i < FILAS - 1; i++) {
        for (int j = 1; j < COLUMNAS - 1; j++) {
            if (mapaActual[i][j] == 0) {
                (*total)++;
                if (luzsala[i][j] >= 1.0f) (*limpias)++;
            }
        }
    }
    return (*limpias == *total);
}

bool haycolisionmuro(Rectangle caja) {
    for (int i = 2; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            if (mapaActual[i][j] == 1 || mapaActual[i][j] == 2) {
                Rectangle cajamuro = { (float)(j * BLOQUE), (float)(i * BLOQUE), (float)BLOQUE, (float)BLOQUE };
                if (CheckCollisionRecs(caja, cajamuro)) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool revisarpuertas(int enemigosVivos, Rectangle cajaJugador) {
    if (enemigosVivos == 0) {
        for (int i = 2; i < FILAS; i++) {
            for (int j = 0; j < COLUMNAS; j++) {
                if (mapaActual[i][j] == 2) {
                    mapaActual[i][j] = 3;
                }
            }
        }
    }

    for (int i = 2; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            if (mapaActual[i][j] == 3) {
                Rectangle cajapuerta = { (float)(j * BLOQUE), (float)(i * BLOQUE), (float)BLOQUE, (float)BLOQUE };
                if (CheckCollisionRecs(cajaJugador, cajapuerta)) {
                    return true;
                }
            }
        }
    }
    return false;
}

void dibujarmapa(void) {
    // Empezamos en fila 2 para dejar las filas 0 y 1 negras para el HUD
    for (int i = 2; i < FILAS; i++) {
        for (int j = 0; j < COLUMNAS; j++) {
            int x = j * BLOQUE;
            int y = i * BLOQUE;

            if (mapaActual[i][j] == 0) {
                Color piso = ColorLerp((Color){25, 25, 30, 255}, (Color){60, 110, 75, 255}, luzsala[i][j]);
                DrawRectangle(x, y, BLOQUE, BLOQUE, piso);
            } else if (mapaActual[i][j] == 1) {
                DrawRectangle(x, y, BLOQUE, BLOQUE, DARKGRAY);
            } else if (mapaActual[i][j] == 2) {
                DrawRectangle(x, y, BLOQUE, BLOQUE, MAROON);
            } else if (mapaActual[i][j] == 3) {
                DrawRectangle(x, y, BLOQUE, BLOQUE, LIME);
            }
        }
    }
}