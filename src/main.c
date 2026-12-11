#include "raylib.h"
#include "raymath.h"
#include "tipos.h"
#include "mapa.h"
#include "jugador.h"
#include "hada.h"
#include "enemigos.h"
#include "estructuras.h"
#include "dialogo.h"
#include "luces.h"
#include "rostro.h"

static const char *nombresala[4] = {
    "Sala 1 - La entrada", "Sala 2 - La emboscada",
    "Sala 3 - Arena del minijefe", "Sala 4 - Salon del Rey Brujo"
};

static void textocentrado(const char *t, int y, int tam, Color c) {
    DrawText(t, (ANCHO - MeasureText(t, tam)) / 2, y, tam, c);
}

static void reiniciarpartida(struct jugador *vism, int *salaActual) {
    *vism = (struct jugador){ {120.0f, 180.0f}, {0.0f, 1.0f}, 120.0f, 3, 3, 0.0f, false, 0.0f };
    *salaActual = 0;
    listavaciaritems();
    colavaciar();
    cargarsala(0);
    colaencolar(nombresala[0], 2.5f);
}

int main(void) {
    InitWindow(ANCHO * 3, (ALTO - OFFY) * 3, "Vism and The Black World");
    SetTargetFPS(60);

    RenderTexture2D pantalla = LoadRenderTexture(ANCHO, ALTO - OFFY);
    SetTextureFilter(pantalla.texture, TEXTURE_FILTER_POINT);

    Camera2D camara = { 0 };
    camara.target = (Vector2){ 0.0f, (float)OFFY };
    camara.zoom = 1.0f;

    iniciarluces();
    iniciarrostro();            // si faltan los CSV, el jefe se queda como cuadro morado
    cargarspritesjugador();     // si no existe assets/vism.png, usa el cuadro blanco

    struct jugador vism = { {120.0f, 180.0f}, {0.0f, 1.0f}, 120.0f, 3, 3, 0.0f, false, 0.0f };
    struct hada hada = { {120.0f, 180.0f}, 18.0f, 4.0f };

    int salaActual = 0;
    Rectangle hitboxespada = { 0 };
    int limpias = 0, total = 0;
    bool fase2 = false;
    bool inmortal = false; //INMORTAL SOLO PARA PROBAR

    cargarsala(salaActual);
    pilapush(ESTADO_MENU);

    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        int estado = pilatope();

        // 1. Logica segun el estado (PILA)
        switch (estado) {
            case ESTADO_MENU:
                if (IsKeyPressed(KEY_ENTER)) {
                    reiniciarpartida(&vism, &salaActual);
                    pilapush(ESTADO_JUEGO);
                }
                break;

            case ESTADO_PAUSA:
                if (IsKeyPressed(KEY_P)) pilapop();
                break;

            case ESTADO_DIALOGO:
                if (actualizardialogo()) {
                    int ef = efectodialogo();
                    if (ef == EFECTO_MITAD_VIDA) enemigo[0].vida /= 2;
                    else if (ef == EFECTO_CASTIGO && vism.vida > 1) vism.vida--;
                    pilapop();
                }
                break;

            case ESTADO_DERROTA:
            case ESTADO_VICTORIA:
                if (IsKeyPressed(KEY_ENTER)) {
                    pilavaciar();
                    pilapush(ESTADO_MENU);
                }
                break;

            case ESTADO_JUEGO: {
                if (IsKeyPressed(KEY_P)) { pilapush(ESTADO_PAUSA); break; }

                // --- TRUCOS DE PRUEBA (quitar antes de entregar) ---
                if (IsKeyPressed(KEY_F1)) inmortal = !inmortal;
                if (IsKeyPressed(KEY_F2) && salaActual < 3) {   // saltar directo al jefe
                    salaActual = 3;
                    cargarsala(salaActual);
                    listavaciaritems();
                    vism.posicion = (Vector2){ 120.0f, 180.0f };
                    colaencolar(nombresala[salaActual], 2.5f);
                    iniciardialogo();
                    pilapush(ESTADO_DIALOGO);
                    break;
                }
                if (inmortal) vism.vida = vism.vidaMax;

                hitboxespada = actualizarjugador(&vism, deltaTime);
                actualizarhada(&hada, vism);
                int vivos = actualizarenemigos(&vism, hitboxespada, deltaTime);
                actualizarproyectiles(&vism, deltaTime);
                colaactualizar(deltaTime);

                Rectangle cajavism = { vism.posicion.x, vism.posicion.y, 12.0f, 12.0f };
                listarecogeritems(cajavism, &vism);

                bool purificada = salapurificada(&limpias, &total);
                if (!purificada) {
                    aparecerenemigos(salaActual, vivos, vism.posicion, deltaTime);
                }

                // La puerta solo abre con 0 enemigos y la sala 100% purificada
                int pendientes = purificada ? vivos : 1;
                if (vivos == 0 && purificada && salaActual == 3) {
                    pilapop();
                    pilapush(ESTADO_VICTORIA);
                    break;
                }

                if (revisarpuertas(pendientes, cajavism)) {
                    vism.vidaMax++;
                    vism.vida = vism.vidaMax;   // +1 corazon y se cura por completo
                    salaActual++;
                    if (salaActual < 4) {
                        cargarsala(salaActual);
                        listavaciaritems();
                        vism.posicion = (Vector2){ 120.0f, 180.0f };
                        colaencolar(nombresala[salaActual], 2.5f);
                        if (salaActual == 3) {          // el jefe final te habla antes de pelear
                            iniciardialogo();
                            pilapush(ESTADO_DIALOGO);
                        }
                    }
                }

                if (vism.vida <= 0) {
                    pilapop();
                    pilapush(ESTADO_DERROTA);
                }
            } break;
        }

        estado = pilatope();

        // 2. Rostro del Rey Brujo: expresion segun lo que le pasa
        if (estado != ESTADO_PAUSA) {
            int expresion = EXP_SERIO;
            Vector2 haciajugador = { 0.0f, 1.0f };
            fase2 = false;

            if (salaActual == 3 && enemigo[0].activo && enemigo[0].tipo == 2) {
                haciajugador = Vector2Normalize(Vector2Subtract(vism.posicion, enemigo[0].posicion));
                fase2 = (enemigo[0].vida <= 10);

                if (estado == ESTADO_DIALOGO) expresion = expresiondialogo();
                else if (enemigo[0].tiempogolpe > 0.0f) expresion = EXP_TRISTE;     // lo acabas de golpear
                else if (enemigo[0].tiempomaldicion > 0.0f && enemigo[0].tiempomaldicion < 0.6f) expresion = EXP_FELIZ;
                else if (fase2) expresion = EXP_ENOJADO;
            }
            actualizarrostro(deltaTime, expresion, haciajugador);
        }

        // 3. Texturas auxiliares (rostro 3D y mapa de luz) ANTES de dibujar a pantalla
        renderizarrostro(fase2);
        prepararluces(vism, hada, salaActual);

        // 4. Dibujo
        BeginTextureMode(pantalla);
            ClearBackground(BLACK);

            if (estado == ESTADO_MENU) {
                textocentrado("Vism and The Black World", 50, 14, (Color){ 200, 130, 255, 255 });
                textocentrado("ENTER - Jugar", 90, 10, RAYWHITE);
                textocentrado("ESC - Salir", 106, 10, RAYWHITE);
                textocentrado("WASD mover  SHIFT escudo", 140, 10, LIGHTGRAY);
                textocentrado("CLIC DER espada  CLIC IZQ luz  P pausa", 154, 10, LIGHTGRAY);
            } else {
                BeginMode2D(camara);
                    dibujarmapa();
                    listadibujaritems();
                    dibujarenemigos(vism.posicion);
                    if (salaActual == 3 && enemigo[0].activo && enemigo[0].tipo == 2) {
                        dibujarrostro((Vector2){ enemigo[0].posicion.x + 12.0f, enemigo[0].posicion.y + 12.0f }, 44.0f);
                    }
                    dibujarjugador(vism, hitboxespada, salaActual);
                    dibujarhada(hada);
                EndMode2D();

                aplicarluces();   // oscuridad + luces (no afecta al HUD)

                dibujarhud(vism, salaActual);
                DrawText(TextFormat("Pureza: %d%%", (total > 0) ? limpias * 100 / total : 0), 100, 8, 10, LIGHTGRAY);
                if (inmortal) DrawText("INMORTAL", 8, 30, 10, GOLD);
                if (salaActual == 3 && !rostrolisto()) DrawText(TextFormat("ROSTRO: %s", rostroerror()), 8, 44, 10, ORANGE);

                if (salaActual == 3 && enemigo[0].activo && enemigo[0].tipo == 2) {   // barra de vida del jefe
                    DrawRectangle(60, 22, 136, 4, (Color){ 40, 0, 40, 255 });
                    DrawRectangle(60, 22, 136 * enemigo[0].vida / 30, 4, (Color){ 170, 70, 255, 255 });
                }

                const char *sub = colatexto();
                if (sub && estado != ESTADO_DIALOGO) {
                    DrawRectangle(0, 168, ANCHO, 16, (Color){ 0, 0, 0, 160 });
                    textocentrado(sub, 171, 10, WHITE);
                }

                if (estado == ESTADO_DIALOGO) dibujardialogo();
                if (estado == ESTADO_PAUSA) {
                    DrawRectangle(0, 0, ANCHO, ALTO - OFFY, (Color){ 0, 0, 0, 150 });
                    textocentrado("PAUSA", 80, 20, RAYWHITE);
                    textocentrado("P - continuar", 108, 10, LIGHTGRAY);
                }
                if (estado == ESTADO_DERROTA) {
                    DrawRectangle(0, 0, ANCHO, ALTO - OFFY, (Color){ 0, 0, 0, 180 });
                    textocentrado("DERROTA", 80, 20, RED);
                    textocentrado("ENTER - menu", 108, 10, LIGHTGRAY);
                }
                if (estado == ESTADO_VICTORIA) {
                    DrawRectangle(0, 0, ANCHO, ALTO - OFFY, (Color){ 0, 0, 0, 150 });
                    textocentrado("VICTORIA", 80, 20, GOLD);
                    textocentrado("ENTER - menu", 108, 10, LIGHTGRAY);
                }
            }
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

    liberardialogo();
    liberarluces();
    liberarrostro();
    liberarspritesjugador();
    listavaciaritems();
    colavaciar();
    pilavaciar();
    UnloadRenderTexture(pantalla);
    CloseWindow();
    return 0;
}