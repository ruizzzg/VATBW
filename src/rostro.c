#include "rostro.h"
#include "raymath.h"
#include "rlgl.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "rutas.h"

#define TOTAL_NODOS 88
#define MAX_TRIANGULOS 148
#define TAM_RT 128

#define OJO_IZQ 1
#define OJO_DER 2
#define CEJA_IZQ 3
#define CEJA_DER 4
#define BOCA 6

/* GRAFO: lista de adyacencia de la malla */
struct nodovecino {
    int destino;
    struct nodovecino *sig;
};

static Vector3 expr[TOTAL_EXPRESIONES][TOTAL_NODOS];  /* una malla por expresion */
static Vector3 actual[TOTAL_NODOS];                    /* malla en morphing */
static Vector3 normal[TOTAL_NODOS];
static struct nodovecino *grafo[TOTAL_NODOS];
static int triangulo[MAX_TRIANGULOS][4];
static int totaltriangulos = 0;

static int expresionobjetivo = EXP_SERIO;
static float yaw = 0.0f, pitch = 0.0f;
static RenderTexture2D rt;
static Texture2D texpiel;
static bool listo = false;

static char errorrostro[160] = "";

static FILE *abrirasset(const char *nombre) {
    const char *ruta = buscarasset(nombre);
    if (!ruta) {
        snprintf(errorrostro, sizeof(errorrostro), "No encuentro %s", nombre);
        return NULL;
    }
    return fopen(ruta, "r");
}

static bool cargarvertices(const char *archivo, int e) {
    FILE *f = abrirasset(archivo);
    if (!f) return false;
    float x, y, z;
    char region[32];
    int i = 0;
    while (i < TOTAL_NODOS && fscanf(f, "%f, %f, %f, %31s", &x, &y, &z, region) == 4) {
        expr[e][i] = (Vector3){ x, y, z };
        i++;
    }
    fclose(f);
    return i == TOTAL_NODOS;
}

static bool cargararistas(const char *archivo) {
    FILE *f = abrirasset(archivo);
    if (!f) return false;
    int a, b;
    while (fscanf(f, "%d, %d", &a, &b) == 2) {
        if (a < 0 || a >= TOTAL_NODOS || b < 0 || b >= TOTAL_NODOS) continue;
        struct nodovecino *n = malloc(sizeof *n);
        n->destino = b;
        n->sig = grafo[a];
        grafo[a] = n;
    }
    fclose(f);
    return true;
}

static bool cargartriangulos(const char *archivo) {
    FILE *f = abrirasset(archivo);
    if (!f) return false;
    totaltriangulos = 0;
    while (totaltriangulos < MAX_TRIANGULOS &&
           fscanf(f, "%d, %d, %d, %d", &triangulo[totaltriangulos][0], &triangulo[totaltriangulos][1],
                  &triangulo[totaltriangulos][2], &triangulo[totaltriangulos][3]) == 4) {
        totaltriangulos++;
    }
    fclose(f);
    return totaltriangulos > 0;
}

/* Textura procedural: piel enferma con manchas de oscuridad y venas moradas */
static void generartextura(void) {
    Image ruido = GenImagePerlinNoise(128, 128, 0, 0, 5.0f);
    Image venas = GenImagePerlinNoise(128, 128, 60, 40, 9.0f);
    Color *pr = LoadImageColors(ruido);
    Color *pv = LoadImageColors(venas);
    Image img = GenImageColor(128, 128, BLACK);

    Color piel = { 120, 100, 115, 255 };
    Color oscuro = { 18, 8, 28, 255 };

    for (int y = 0; y < 128; y++) {
        for (int x = 0; x < 128; x++) {
            float n = pr[y * 128 + x].r / 255.0f;
            float v = pv[y * 128 + x].r / 255.0f;
            float k = Clamp((0.65f - n) * 2.5f, 0.0f, 1.0f);   /* zonas contaminadas */
            Color c = {
                (unsigned char)(piel.r + (oscuro.r - piel.r) * k),
                (unsigned char)(piel.g + (oscuro.g - piel.g) * k),
                (unsigned char)(piel.b + (oscuro.b - piel.b) * k),
                255
            };
            if (fabsf(v - 0.5f) < 0.03f) c = (Color){ 110, 30, 170, 255 };   /* venas */
            ImageDrawPixel(&img, x, y, c);
        }
    }

    texpiel = LoadTextureFromImage(img);
    UnloadImageColors(pr);
    UnloadImageColors(pv);
    UnloadImage(ruido);
    UnloadImage(venas);
    UnloadImage(img);
}

bool iniciarrostro(void) {
    const char *nombres[TOTAL_EXPRESIONES] = {
        "vertices_serio.csv", "vertices_feliz.csv", "vertices_triste.csv", "vertices_enojado.csv"
    };
    for (int e = 0; e < TOTAL_EXPRESIONES; e++) {
        if (!cargarvertices(nombres[e], e)) { TraceLog(LOG_ERROR, "ROSTRO: %s", errorrostro); return false; }
    }
    if (!cargararistas("aristas.csv")) { TraceLog(LOG_ERROR, "ROSTRO: %s", errorrostro); return false; }
    if (!cargartriangulos("triangulos.csv")) { TraceLog(LOG_ERROR, "ROSTRO: %s", errorrostro); return false; }
    TraceLog(LOG_INFO, "ROSTRO: malla cargada (%d triangulos)", totaltriangulos);

    for (int i = 0; i < TOTAL_NODOS; i++) actual[i] = expr[EXP_SERIO][i];

    generartextura();
    rt = LoadRenderTexture(TAM_RT, TAM_RT);
    SetTextureFilter(rt.texture, TEXTURE_FILTER_BILINEAR);
    listo = true;
    return true;
}

bool rostrolisto(void) { return listo; }
const char *rostroerror(void) { return errorrostro; }

/* Normales unitarias por vertice (promedio de las normales de sus caras) */
static void calcularnormales(void) {
    for (int i = 0; i < TOTAL_NODOS; i++) normal[i] = (Vector3){ 0.0f, 0.0f, 0.0f };

    for (int t = 0; t < totaltriangulos; t++) {
        int a = triangulo[t][0], b = triangulo[t][1], c = triangulo[t][2];
        if (a >= TOTAL_NODOS || b >= TOTAL_NODOS || c >= TOTAL_NODOS) continue;
        Vector3 e1 = Vector3Subtract(actual[b], actual[a]);
        Vector3 e2 = Vector3Subtract(actual[c], actual[a]);
        Vector3 n = Vector3CrossProduct(e1, e2);
        if (n.z < 0.0f) n = Vector3Negate(n);           /* que mire hacia afuera */
        normal[a] = Vector3Add(normal[a], n);
        normal[b] = Vector3Add(normal[b], n);
        normal[c] = Vector3Add(normal[c], n);
    }
    for (int i = 0; i < TOTAL_NODOS; i++) normal[i] = Vector3Normalize(normal[i]);
}

void actualizarrostro(float deltaTime, int expresion, Vector2 haciaJugador) {
    if (!listo) return;
    expresionobjetivo = expresion;
    float k = 1.0f - expf(-6.0f * deltaTime);

    /* Morphing continuo hacia la expresion objetivo */
    for (int i = 0; i < TOTAL_NODOS; i++) {
        actual[i] = Vector3Lerp(actual[i], expr[expresionobjetivo][i], k);
    }
    calcularnormales();

    /* El rostro gira hacia el jugador */
    yaw += (haciaJugador.x * 35.0f - yaw) * k;
    pitch += (haciaJugador.y * 20.0f - pitch) * k;
}

static void pasada(bool texturizada) {
    Vector3 luzdir = Vector3Normalize((Vector3){ 0.5f, 0.7f, 1.0f });

    for (int t = 0; t < totaltriangulos; t++) {
        int zona = triangulo[t][3];
        bool plano = (zona == OJO_IZQ || zona == OJO_DER || zona == CEJA_IZQ ||
                      zona == CEJA_DER || zona == BOCA);
        if (plano == texturizada) continue;

        for (int k = 0; k < 3; k++) {
            int vi = triangulo[t][k];
            if (vi >= TOTAL_NODOS) continue;

            float d = Vector3DotProduct(normal[vi], luzdir);
            float br = Clamp(0.25f + 0.85f * fmaxf(d, 0.0f), 0.0f, 1.0f);

            Color c = { (unsigned char)(255 * br), (unsigned char)(255 * br), (unsigned char)(255 * br), 255 };
            if (zona == OJO_IZQ || zona == OJO_DER) c = (Color){ 255, 50, 90, 255 };            /* ojos brillantes */
            else if (zona == CEJA_IZQ || zona == CEJA_DER) c = (Color){ 10, 5, 15, 255 };
            else if (zona == BOCA) c = (Color){ (unsigned char)(80 * br), (unsigned char)(10 * br), (unsigned char)(50 * br), 255 };

            rlColor4ub(c.r, c.g, c.b, c.a);
            rlTexCoord2f((actual[vi].x + 1.0f) / 2.0f, 1.0f - (actual[vi].y + 1.0f) / 2.0f);
            rlVertex3f(actual[vi].x, actual[vi].y, actual[vi].z);
        }
    }
}

void renderizarrostro(bool mostrararistas) {
    if (!listo) return;

    Camera3D cam = { 0 };
    cam.position = (Vector3){ 0.0f, 0.0f, 2.6f };
    cam.target = (Vector3){ 0.0f, 0.0f, 0.0f };
    cam.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    cam.fovy = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    BeginTextureMode(rt);
        ClearBackground(BLANK);
        BeginMode3D(cam);
            rlDisableBackfaceCulling();   /* el orden de los vertices del CSV no es consistente */
            rlPushMatrix();
                rlRotatef(yaw, 0.0f, 1.0f, 0.0f);
                rlRotatef(pitch, 1.0f, 0.0f, 0.0f);

                rlSetTexture(texpiel.id);
                rlBegin(RL_TRIANGLES);
                    pasada(true);          /* piel con textura */
                rlEnd();
                rlSetTexture(0);

                rlBegin(RL_TRIANGLES);
                    pasada(false);         /* ojos, cejas y boca (color plano) */
                rlEnd();

                if (mostrararistas) {      /* recorre el GRAFO: grietas de corrupcion */
                    rlBegin(RL_LINES);
                        rlColor4ub(170, 70, 255, 200);
                        for (int i = 0; i < TOTAL_NODOS; i++) {
                            for (struct nodovecino *v = grafo[i]; v; v = v->sig) {
                                rlVertex3f(actual[i].x, actual[i].y, actual[i].z + 0.01f);
                                rlVertex3f(actual[v->destino].x, actual[v->destino].y, actual[v->destino].z + 0.01f);
                            }
                        }
                    rlEnd();
                }
            rlPopMatrix();
            rlEnableBackfaceCulling();
        EndMode3D();
    EndTextureMode();
}

void dibujarrostro(Vector2 centro, float tam) {
    if (!listo) return;
    float flota = sinf((float)GetTime() * 2.5f) * 3.0f;   /* cara voladora */

    DrawEllipse((int)centro.x, (int)(centro.y + tam * 0.45f), tam * 0.3f, tam * 0.08f, (Color){ 0, 0, 0, 110 });
    DrawTexturePro(rt.texture,
                   (Rectangle){ 0.0f, 0.0f, (float)TAM_RT, -(float)TAM_RT },
                   (Rectangle){ centro.x - tam / 2, centro.y - tam / 2 + flota, tam, tam },
                   (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
}

void liberarrostro(void) {
    if (!listo) return;
    for (int i = 0; i < TOTAL_NODOS; i++) {
        while (grafo[i]) {
            struct nodovecino *viejo = grafo[i];
            grafo[i] = viejo->sig;
            free(viejo);
        }
    }
    UnloadTexture(texpiel);
    UnloadRenderTexture(rt);
    listo = false;
}