#include "luces.h"
#include "mapa.h"
#include <math.h>
#include "enemigos.h"

static RenderTexture2D mascara;
static Texture2D texluz;

void iniciarluces(void) {
    mascara = LoadRenderTexture(ANCHO, ALTO - OFFY);
    Image img = GenImageGradientRadial(64, 64, 0.0f, WHITE, BLACK);
    texluz = LoadTextureFromImage(img);
    UnloadImage(img);
    SetTextureFilter(texluz, TEXTURE_FILTER_BILINEAR);
}

static void luz(float x, float y, float radio, Color c) {
    Rectangle src = { 0.0f, 0.0f, (float)texluz.width, (float)texluz.height };
    Rectangle dst = { x - radio, y - radio, radio * 2.0f, radio * 2.0f };
    DrawTexturePro(texluz, src, dst, (Vector2){ 0.0f, 0.0f }, 0.0f, c);
}

void prepararluces(struct jugador vism, struct hada hada, int salaActual) {
    float t = (float)GetTime();
    unsigned char amb = (salaActual == 3) ? 35 : 55;   /* sala del jefe mas oscura */

    BeginTextureMode(mascara);
        ClearBackground((Color){ amb, amb, (unsigned char)(amb + 20), 255 });   /* luz AMBIENTAL */
        BeginBlendMode(BLEND_ADDITIVE);
            /* Luz 1: lampara de la sala (tenue, fria, grande) */
            luz(ANCHO / 2.0f, (ALTO - OFFY) / 2.0f, 150.0f, (Color){ 60, 55, 85, 255 });

            /* Suelo purificado brilla un poco */
            for (int i = 3; i < FILAS; i++) {
                for (int j = 0; j < COLUMNAS; j++) {
                    if (mapaActual[i][j] == 0 && luzsala[i][j] >= 1.0f) {
                        DrawRectangle(j * BLOQUE, i * BLOQUE - OFFY, BLOQUE, BLOQUE, (Color){ 25, 55, 35, 255 });
                    }
                }
            }

            /* Luz 2: el hada es un foco calido (parpadea ligeramente) */
            float parpadeo = 1.0f + 0.06f * sinf(t * 13.0f);
            luz(hada.posicion.x, hada.posicion.y - OFFY, 80.0f * parpadeo, (Color){ 255, 220, 140, 255 });

            /* Halo minimo alrededor del jugador para no perderlo */
            luz(vism.posicion.x + 6.0f, vism.posicion.y + 6.0f - OFFY, 30.0f, (Color){ 50, 50, 60, 255 });
            /* Spotlight morado sobre los jefes */
            for (int i = 0; i < MAXENEMIGOS; i++) {
                if (enemigo[i].activo && enemigo[i].tipo > 0) {
                    luz(enemigo[i].posicion.x + 12.0f, enemigo[i].posicion.y + 12.0f - OFFY,
                        (enemigo[i].tipo == 2) ? 70.0f : 45.0f, (Color){ 150, 70, 200, 255 });
                }
            }

            /* Escudo de luz que genera el hada */
            if (vism.escudo) {
                luz(vism.posicion.x + 6.0f, vism.posicion.y + 6.0f - OFFY, 42.0f, (Color){ 120, 170, 255, 255 });
            }
        EndBlendMode();
    EndTextureMode();
}

void aplicarluces(void) {
    BeginBlendMode(BLEND_MULTIPLIED);
        DrawTextureRec(mascara.texture,
                       (Rectangle){ 0.0f, 0.0f, (float)ANCHO, -(float)(ALTO - OFFY) },
                       (Vector2){ 0.0f, 0.0f }, WHITE);
    EndBlendMode();
}

void liberarluces(void) {
    UnloadRenderTexture(mascara);
    UnloadTexture(texluz);
}