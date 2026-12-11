#include "enemigos.h"
#include "raymath.h"
#include "mapa.h"
#include "estructuras.h"
#include "rostro.h"
#include "jugador.h"    

struct enemigo enemigo[MAXENEMIGOS];
struct proyectil proyectil[MAXPROYECTILES];

static float tiempospawn = 0.0f;

void reiniciarenemigos(void) {
    for (int i = 0; i < MAXENEMIGOS; i++) {
        enemigo[i].activo = false;
        enemigo[i].tiempoproyectil = 0.0f;
        enemigo[i].escudo = false;
        enemigo[i].tiempogolpe = 0.0f;
        enemigo[i].tiempomaldicion = 0.0f;
    }
    for (int i = 0; i < MAXPROYECTILES; i++) {
        proyectil[i].activo = false;
    }
    tiempospawn = 0.0f;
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
            enemigo[0] = (struct enemigo){ {7 * BLOQUE, 4 * BLOQUE}, 10, 30.0f, true, 1, 0.0f };
            break;
        case 3:
            enemigo[0] = (struct enemigo){ {7 * BLOQUE, 4 * BLOQUE}, 30, 30.0f, true, 2, 0.0f };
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

        if (enemigo[i].tiempogolpe > 0.0f) enemigo[i].tiempogolpe -= deltaTime;

        // Los jefes tienen escudo mientras estén sobre suelo sin purificar
        enemigo[i].escudo = false;
        if (enemigo[i].tipo > 0) {
            int cf = (int)((enemigo[i].posicion.y + tamano / 2) / BLOQUE);
            int cc = (int)((enemigo[i].posicion.x + tamano / 2) / BLOQUE);
            if (cf >= 0 && cf < FILAS && cc >= 0 && cc < COLUMNAS) {
                enemigo[i].escudo = (luzsala[cf][cc] < 1.0f);
            }
        }

        if (vism->tiempoataque > 0.0f && enemigo[i].tiempogolpe <= 0.0f &&
            CheckCollisionRecs(hitboxespada, cajaenemigo)) {
            enemigo[i].tiempogolpe = 0.3f;
            enemigo[i].posicion = Vector2Subtract(enemigo[i].posicion, Vector2Scale(dirEnemigo, 10.0f));
            if (!enemigo[i].escudo) {
                enemigo[i].vida--;
                if (enemigo[i].vida <= 0) {
                    enemigo[i].activo = false;
                    if (GetRandomValue(0, 99) < 25) listaagregaritem(enemigo[i].posicion, ITEM_VIDA);
                    continue;
                }
            }
        }   

        vivos++;

        if (CheckCollisionRecs(cajavism, cajaenemigo) && vism->tiempoescudo <= 0.0f) {
            if (vism->escudo) {
                enemigo[i].posicion = Vector2Subtract(enemigo[i].posicion, Vector2Scale(dirEnemigo, 15.0f));
                vism->escudouso += 0.2f;   /* cada golpe bloqueado gasta energia */
            } else {
                vism->vida--;
                vism->tiempoescudo = 1.0f;
            }
        }

        // Rey Brujo: remaldice la zona alrededor de él cada 5 s
        if (enemigo[i].tipo == 2) {
            enemigo[i].tiempomaldicion += deltaTime;
            if (enemigo[i].tiempomaldicion >= 5.0f) {
                enemigo[i].tiempomaldicion = 0.0f;
                Vector2 cb = { enemigo[i].posicion.x + 12.0f, enemigo[i].posicion.y + 12.0f };
                for (int a = 0; a < FILAS; a++) {
                    for (int b = 0; b < COLUMNAS; b++) {
                        Vector2 cc2 = { b * BLOQUE + 8.0f, a * BLOQUE + 8.0f };
                        if (Vector2Distance(cb, cc2) <= 48.0f) luzsala[a][b] = 0.0f;
                    }
                }
            }
        }

        if (enemigo[i].tipo > 0) {
            enemigo[i].tiempoproyectil += deltaTime;
            if (enemigo[i].tiempoproyectil >= 1.5f) {
                enemigo[i].tiempoproyectil = 0.0f;

                int cantidadBalas = (enemigo[i].tipo == 1) ? 1 : 3;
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

// Mientras la sala no esté purificada siguen apareciendo enemigos en zonas oscuras
void aparecerenemigos(int sala, int vivos, Vector2 posJugador, float deltaTime) {
    if (vivos >= 7) return;

    tiempospawn += deltaTime;
    float intervalo = (sala == 1) ? 6.0f : 9.0f;
    if (tiempospawn < intervalo) return;
    tiempospawn = 0.0f;

    for (int n = 0; n < 30; n++) {
        int fi = GetRandomValue(3, FILAS - 2);
        int co = GetRandomValue(1, COLUMNAS - 2);
        Vector2 pc = { (float)(co * BLOQUE), (float)(fi * BLOQUE) };

        if (mapaActual[fi][co] == 0 && luzsala[fi][co] < 1.0f && Vector2Distance(pc, posJugador) > 64.0f) {
            for (int k = 0; k < MAXENEMIGOS; k++) {
                if (!enemigo[k].activo) {
                    enemigo[k] = (struct enemigo){ pc, 2 + sala / 2, 50.0f + sala * 8.0f, true, 0, 0.0f };
                    return;
                }
            }
            return;
        }
    }
}

void actualizarproyectiles(struct jugador *vism, float deltaTime) {
    Rectangle cajavism = { vism->posicion.x, vism->posicion.y, 12.0f, 12.0f };

    for (int k = 0; k < MAXPROYECTILES; k++) {
        if (!proyectil[k].activo) continue;

        proyectil[k].posicion = Vector2Add(proyectil[k].posicion, Vector2Scale(proyectil[k].velocidad, deltaTime));
        Rectangle cajaproyectil = { proyectil[k].posicion.x, proyectil[k].posicion.y, 4.0f, 4.0f };

        if (proyectil[k].posicion.x < 0 || proyectil[k].posicion.x > ANCHO ||
            proyectil[k].posicion.y < OFFY || proyectil[k].posicion.y > ALTO) {
            proyectil[k].activo = false;
        } else if (CheckCollisionRecs(cajavism, cajaproyectil)) {
            proyectil[k].activo = false;
            if (vism->escudo) {
                vism->escudouso += 0.1f;
            } else if (vism->tiempoescudo <= 0.0f) {
                vism->vida--;
                vism->tiempoescudo = 1.0f;
            }
        }
    }
}

void dibujarenemigos(Vector2 posJugador) {
    for (int i = 0; i < MAXENEMIGOS; i++) {
        if (!enemigo[i].activo) continue;

        int tamano = (enemigo[i].tipo == 0) ? 12 : 24;

        if (enemigo[i].tipo == 0) {
            // Slime negro: rebota aplastandose y estirandose
            float rebote = sinf((float)GetTime() * 6.0f + i);
            float w = 6.0f + rebote * 0.8f;
            float h = 5.0f - rebote * 0.8f;
            float cx = enemigo[i].posicion.x + 6.0f;
            float cy = enemigo[i].posicion.y + 12.0f - h;   // pegado al fondo de su caja
            DrawEllipse((int)cx, (int)cy, w + 1.0f, h + 1.0f, (Color){ 120, 90, 160, 255 });   // borde para verlo en lo oscuro
            DrawEllipse((int)cx, (int)cy, w, h, (Color){ 8, 8, 12, 255 });
            DrawRectangle((int)cx - 3, (int)cy - 1, 2, 2, WHITE);   // ojitos
            DrawRectangle((int)cx + 1, (int)cy - 1, 2, 2, WHITE);
        } else if (enemigo[i].tipo == 1) {
            // Minijefe: Vism oscuro que mira hacia el jugador
            Vector2 dir = Vector2Normalize(Vector2Subtract(posJugador, enemigo[i].posicion));
            dibujarvismoscuro(enemigo[i].posicion, dir);
        } else {
            // Rey Brujo: si el rostro cargo, lo dibuja main.c
            if (!rostrolisto()) {
                DrawRectangle((int)enemigo[i].posicion.x, (int)enemigo[i].posicion.y, tamano, tamano, PURPLE);
            }
        }

        if (enemigo[i].escudo) {
            DrawRectangleLines((int)enemigo[i].posicion.x - 2, (int)enemigo[i].posicion.y - 2,
                               tamano + 4, tamano + 4, SKYBLUE);
        }
    }

    for (int i = 0; i < MAXPROYECTILES; i++) {
        if (proyectil[i].activo) {
            DrawRectangle((int)proyectil[i].posicion.x, (int)proyectil[i].posicion.y, 4, 4, MAGENTA);
        }
    }
}

void dibujarenemigos3d(void) {
    for (int i = 0; i < MAXENEMIGOS; i++) {
        if (!enemigo[i].activo) continue;
        Vector2 p = enemigo[i].posicion;

        if (enemigo[i].tipo == 0) {
            // Slime negro con ojitos blancos
            DrawSphere((Vector3){ p.x + 6.0f, 5.0f, p.y + 6.0f }, 6.0f, (Color){ 20, 20, 32, 255 });
            DrawCube((Vector3){ p.x + 3.8f, 6.5f, p.y + 11.8f }, 2.0f, 2.0f, 1.0f, WHITE);
            DrawCube((Vector3){ p.x + 8.2f, 6.5f, p.y + 11.8f }, 2.0f, 2.0f, 1.0f, WHITE);
        } else if (enemigo[i].tipo == 1) {
            // Minijefe: version oscura de Vism con ojitos blancos
            DrawCube((Vector3){ p.x + 12.0f, 12.0f, p.y + 12.0f }, 24.0f, 24.0f, 24.0f, (Color){ 60, 35, 90, 255 });
            DrawCube((Vector3){ p.x + 7.0f, 15.0f, p.y + 24.2f }, 3.0f, 3.0f, 1.0f, WHITE);
            DrawCube((Vector3){ p.x + 17.0f, 15.0f, p.y + 24.2f }, 3.0f, 3.0f, 1.0f, WHITE);
        } else {
            DrawCube((Vector3){ p.x + 12.0f, 12.0f, p.y + 12.0f }, 24.0f, 24.0f, 24.0f, PURPLE);
        }
        if (enemigo[i].escudo) {
            DrawCubeWires((Vector3){ p.x + 12.0f, 12.0f, p.y + 12.0f }, 28.0f, 28.0f, 28.0f, SKYBLUE);
        }
    }
    for (int i = 0; i < MAXPROYECTILES; i++) {
        if (proyectil[i].activo) {
            DrawSphere((Vector3){ proyectil[i].posicion.x + 2.0f, 8.0f, proyectil[i].posicion.y + 2.0f }, 2.5f, MAGENTA);
        }
    }
}