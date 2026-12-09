#include "enemigos.h"
#include "raymath.h"

struct enemigo enemigo[MAXENEMIGOS];
struct proyectil proyectil[MAXPROYECTILES];

void reiniciarenemigos(void) {
    for (int i = 0; i < MAXENEMIGOS; i++) {
        enemigo[i].activo = false;
        enemigo[i].tiempoproyectil = 0.0f;
    }
    for (int i = 0; i < MAXPROYECTILES; i++) {
        proyectil[i].activo = false;
    }
}

void generarenemigossala(int sala) {
    switch (sala) {
        case 0:
            enemigo[0] = (struct enemigo){ {4 * BLOQUE, 4 * BLOQUE}, 2, 45.0f, true, 0, 0.0f };
            enemigo[1] = (struct enemigo){ {8 * BLOQUE, 4 * BLOQUE}, 1, 45.0f, true, 0, 0.0f };
            enemigo[2] = (struct enemigo){ {11 * BLOQUE, 4 * BLOQUE}, 2, 45.0f, true, 0, 0.0f };
            break;
        case 1:
            enemigo[0] = (struct enemigo){ {4 * BLOQUE, 4 * BLOQUE}, 2, 65.0f, true, 0, 0.0f };
            enemigo[1] = (struct enemigo){ {8 * BLOQUE, 4 * BLOQUE}, 2, 65.0f, true, 0, 0.0f };
            enemigo[2] = (struct enemigo){ {11 * BLOQUE, 4 * BLOQUE}, 2, 65.0f, true, 0, 0.0f };
            enemigo[3] = (struct enemigo){ {4 * BLOQUE, 8 * BLOQUE}, 2, 65.0f, true, 0, 0.0f };
            enemigo[4] = (struct enemigo){ {11 * BLOQUE, 8 * BLOQUE}, 2, 65.0f, true, 0, 0.0f };
            break;
        case 2:
            enemigo[0] = (struct enemigo){ {7 * BLOQUE, 4 * BLOQUE}, 10, 35.0f, true, 1, 0.0f };
            break;
        case 3:
            enemigo[0] = (struct enemigo){ {7 * BLOQUE, 4 * BLOQUE}, 20, 30.0f, true, 2, 0.0f };
            break;
    }
}

int actualizarenemigos(struct jugador *vism, Rectangle hitboxespada, float deltaTime) {
    Rectangle cajavism = { vism->posicion.x, vism->posicion.y, 12.0f, 12.0f };
    int vivos = 0;

    for (int i = 0; i < MAXENEMIGOS; i++) {
        if (!enemigo[i].activo) continue;

        Vector2 dirEnemigo = Vector2Normalize(Vector2Subtract(vism->posicion, enemigo[i].posicion));
        enemigo[i].posicion = Vector2Add(enemigo[i].posicion, Vector2Scale(dirEnemigo, enemigo[i].velocidad * deltaTime));

        float tamano = (enemigo[i].tipo == 0) ? 12.0f : 24.0f;
        Rectangle cajaenemigo = { enemigo[i].posicion.x, enemigo[i].posicion.y, tamano, tamano };

        if (vism->tiempoataque > 0.0f && CheckCollisionRecs(hitboxespada, cajaenemigo)) {
            enemigo[i].vida--;
            vism->tiempoataque = 0.0f;
            if (enemigo[i].vida <= 0) {
                enemigo[i].activo = false;
                continue;
            }
        }

        vivos++;

        if (CheckCollisionRecs(cajavism, cajaenemigo) && vism->tiempoescudo <= 0.0f) {
            if (vism->escudo && Vector2DotProduct(vism->dirmirada, dirEnemigo) <= -0.5f) {
                enemigo[i].posicion = Vector2Subtract(enemigo[i].posicion, Vector2Scale(dirEnemigo, 15.0f));
            } else {
                vism->vida--;
                vism->tiempoescudo = 1.0f;
            }
        }

        if (enemigo[i].tipo > 0) {
            enemigo[i].tiempoproyectil += deltaTime;
            if (enemigo[i].tiempoproyectil >= 1.5f) {
                enemigo[i].tiempoproyectil = 0.0f;

                int cantidadBalas = (enemigo[i].tipo == 1) ? 1 : 5;
                float angulos[5] = { 0.0f, -0.35f, 0.35f, -0.7f, 0.7f };

                for (int j = 0; j < cantidadBalas; j++) {
                    for (int k = 0; k < MAXPROYECTILES; k++) {
                        if (!proyectil[k].activo) {
                            proyectil[k].activo = true;
                            proyectil[k].posicion = enemigo[i].posicion;
                            Vector2 direcciongiro = Vector2Rotate(dirEnemigo, angulos[j]);
                            proyectil[k].velocidad = Vector2Scale(direcciongiro, 95.0f);
                            break;
                        }
                    }
                }
            }
        }
    }

    return vivos;
}

void actualizarproyectiles(struct jugador *vism, float deltaTime) {
    Rectangle cajavism = { vism->posicion.x, vism->posicion.y, 12.0f, 12.0f };

    for (int k = 0; k < MAXPROYECTILES; k++) {
        if (!proyectil[k].activo) continue;

        proyectil[k].posicion = Vector2Add(proyectil[k].posicion, Vector2Scale(proyectil[k].velocidad, deltaTime));
        Rectangle cajaproyectil = { proyectil[k].posicion.x, proyectil[k].posicion.y, 4.0f, 4.0f };

        if (proyectil[k].posicion.x < 0 || proyectil[k].posicion.x > ANCHO ||
            proyectil[k].posicion.y < 0 || proyectil[k].posicion.y > ALTO) {
            proyectil[k].activo = false;
        } else if (CheckCollisionRecs(cajavism, cajaproyectil)) {
            proyectil[k].activo = false;
            if (!vism->escudo && vism->tiempoescudo <= 0.0f) {
                vism->vida--;
                vism->tiempoescudo = 1.0f;
            }
        }
    }
}

void dibujarenemigos(void) {
    for (int i = 0; i < MAXENEMIGOS; i++) {
        if (enemigo[i].activo) {
            int tamano = (enemigo[i].tipo == 0) ? 12 : 24;
            Color colorEnemigo = (enemigo[i].tipo == 0) ? RED : PURPLE;
            DrawRectangle((int)enemigo[i].posicion.x, (int)enemigo[i].posicion.y, tamano, tamano, colorEnemigo);
        }
    }

    for (int i = 0; i < MAXPROYECTILES; i++) {
        if (proyectil[i].activo) {
            DrawRectangle((int)proyectil[i].posicion.x, (int)proyectil[i].posicion.y, 4, 4, MAGENTA);
        }
    }
}