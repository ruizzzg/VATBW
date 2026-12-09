#include "raylib.h"
#include "raymath.h"
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#define ANCHO 256
#define ALTO 224
#define BLOQUE 16
#define FILAS 14
#define COLUMNAS 16
#define MAXPROYECTILES 20
#define MAXENEMIGOS 10

struct jugador{
    Vector2 posicion;
    Vector2 dirmirada;
    float velocidad;
    int vida;
    int vidaMax;    
    float tiempoataque;
    bool escudo;
    float tiempoescudo;
};

struct enemigo{
    Vector2 posicion;
    int vida;
    float velocidad;
    bool activo;
    int tipo;
    float tiempoproyectil;
};

struct proyectil{
    Vector2 posicion;
    Vector2 velocidad;
    float tiempoproyectil;
    bool activo;
};

int salas[4][FILAS][COLUMNAS] = {
    // SALA 0: Entrada (despejada con 2 bloques aislados y puerta arriba)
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

    // SALA 1: Emboscada (4 pilares internos simetricos)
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

    // SALA 2: Arena del Minijefe (centro amplio, bloques en esquinas)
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

    // SALA 3: Salon del Rey Brujo (columnas laterales, pasillo central, sin puerta)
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

float luzsala[FILAS][COLUMNAS] = {0};
struct enemigo enemigo[MAXENEMIGOS];
struct proyectil proyectil[MAXPROYECTILES];
int mapaActual[FILAS][COLUMNAS];

void cargarsala(int sala){
    for(int i=0; i<FILAS; i++){
        for(int j=0; j<COLUMNAS; j++){
            mapaActual[i][j] = salas[sala][i][j];
            luzsala[i][j] = 0;
        }
    }
    for(int i=0; i<MAXENEMIGOS; i++){
        enemigo[i].activo = false;
        enemigo[i].tiempoproyectil = 0.0f;
    }
    for(int i=0; i<MAXPROYECTILES; i++){
        proyectil[i].activo = false;
    }
    switch(sala){
        case 0:
            // Configuración de la sala 0
            enemigo[0].activo = true, enemigo[0].tipo = 0, 
            enemigo[0].vida = 2, enemigo[0].velocidad = 45.0f,
            enemigo[0].posicion = (Vector2){4* BLOQUE, 4* BLOQUE}; // Primer enemigo 

            enemigo[1].activo = true, enemigo[1].tipo = 0, 
            enemigo[1].vida = 1, enemigo[1].velocidad = 45.0f, 
            enemigo[1].posicion = (Vector2){8* BLOQUE, 4* BLOQUE}; // Segundo enemigo 

            enemigo[2].activo = true, enemigo[2].tipo = 0, 
            enemigo[2].vida = 2, enemigo[2].velocidad = 45.0f,
            enemigo[2].posicion = (Vector2){11* BLOQUE, 4* BLOQUE}; // Tercer enemigo 
            break;
        case 1:
            // Configuración de la sala 1
            enemigo[0].activo = true, enemigo[0].tipo = 0, 
            enemigo[0].vida = 2, enemigo[0].velocidad = 65.0f,
            enemigo[0].posicion = (Vector2){4* BLOQUE, 4* BLOQUE}; // Primer enemigo 

            enemigo[1].activo = true, enemigo[1].tipo = 0, 
            enemigo[1].vida = 2, enemigo[1].velocidad = 65.0f, 
            enemigo[1].posicion = (Vector2){8* BLOQUE, 4* BLOQUE}; // Segundo enemigo 

            enemigo[2].activo = true, enemigo[2].tipo = 0, 
            enemigo[2].vida = 2, enemigo[2].velocidad = 65.0f,
            enemigo[2].posicion = (Vector2){11* BLOQUE, 4* BLOQUE}; // Tercer enemigo 

            enemigo[3].activo = true, enemigo[3].tipo = 0, 
            enemigo[3].vida = 2, enemigo[3].velocidad = 65.0f,
            enemigo[3].posicion = (Vector2){4* BLOQUE, 8* BLOQUE}; // Cuarto enemigo

            enemigo[4].activo = true, enemigo[4].tipo = 0, 
            enemigo[4].vida = 2, enemigo[4].velocidad = 65.0f,
            enemigo[4].posicion = (Vector2){11* BLOQUE, 8* BLOQUE}; // Quinto enemigo
            break;
        case 2:
            // Configuración de la sala 2
            enemigo[0].activo = true, enemigo[0].tipo = 1, 
            enemigo[0].vida = 10, enemigo[0].velocidad = 35.0f,
            enemigo[0].posicion = (Vector2){7* BLOQUE, 4* BLOQUE}; // Primer enemigo 
            break;
        case 3:
            // Configuración de la sala 3
            enemigo[0].activo = true, enemigo[0].tipo = 2, 
            enemigo[0].vida = 20, enemigo[0].velocidad = 30.0f,
            enemigo[0].posicion = (Vector2){7* BLOQUE, 4* BLOQUE}; // Primer enemigo 
            break;
    }
}

int main(int argc, char* argv[]){
    InitWindow(ANCHO*3, ALTO*3, "Vism and The Black World");
    SetTargetFPS(60);
    RenderTexture2D pantalla = LoadRenderTexture(ANCHO, ALTO);
    SetTextureFilter(pantalla.texture, TEXTURE_FILTER_POINT);
    struct jugador vism = {{120.0f, 180.0f}, {0.0f, 1.0f}, 100.0f, 3, 3, 0.0f, false};
    int salaActual = 0;
    cargarsala(salaActual);
    while (!WindowShouldClose()){
        float deltaTime = GetFrameTime();
        // Actualización del juego
        // Movimiento del jugador
        vism.escudo = IsKeyDown(KEY_LEFT_SHIFT); // Mantiene el estado del escudo mientras se presiona la tecla
        float factor = vism.escudo ? 0.5f : 1.0f; // Factor de reducción de velocidad

        Vector2 avance = {0.0f,0.0f};
        Vector2 dir = {0, 0};
        if (IsKeyDown(KEY_W)) dir.y -= 1;
        if (IsKeyDown(KEY_S)) dir.y += 1;
        if (IsKeyDown(KEY_A)) dir.x -= 1;
        if (IsKeyDown(KEY_D)) dir.x += 1;
        if (Vector2Length(dir) > 0) {
            dir = Vector2Normalize(dir);
            avance = Vector2Scale(dir, vism.velocidad * factor * deltaTime);
            vism.dirmirada = dir; // Actualiza la dirección de mirada
        }

        if (IsKeyPressed(KEY_E)){
            Vector2 centro = {vism.posicion.x + 6.0f, vism.posicion.y + 6.0f};
            for (int i = 0; i < FILAS; i++){
                for (int j = 0; j < COLUMNAS; j++){
                    Vector2 centroCelda = {j * BLOQUE + 8.0f, i * BLOQUE + 8.0f};
                    if (Vector2Distance(centro, centroCelda) <= 48.0f){
                        luzsala[i][j] = 1.0f; // Ilumina la celda
                    }
                }
            }
        }

        bool colision = false;
        float nextx = vism.posicion.x + avance.x;
        Rectangle cajavism = {nextx, vism.posicion.y, 12.0f, 12.0f};
        for(int i = 0; i < FILAS; i++){
            for(int j = 0; j < COLUMNAS; j++){
                if(mapaActual[i][j] == 1 || mapaActual[i][j] == 2){
                    Rectangle cajamuro = {j * BLOQUE, i * BLOQUE, BLOQUE, BLOQUE};
                    if(CheckCollisionRecs(cajavism, cajamuro)){
                        colision = true;
                        break;
                    }
                }
            }
        }
        if(colision==false){
            vism.posicion.x = nextx;
        }

        colision = false;
        float nexty = vism.posicion.y + avance.y;
        cajavism = (Rectangle){vism.posicion.x, nexty, 12.0f, 12.0f};
        for(int i = 0; i < FILAS; i++){
            for(int j = 0; j < COLUMNAS; j++){
                if(mapaActual[i][j] == 1 || mapaActual[i][j] == 2){
                    Rectangle cajamuro = {j * BLOQUE, i * BLOQUE, BLOQUE, BLOQUE};
                    if(CheckCollisionRecs(cajavism, cajamuro)){
                        colision = true;
                        break;
                    }
                }
            }
        }
        if(colision==false){
            vism.posicion.y = nexty;
        }
        cajavism = (Rectangle){vism.posicion.x, vism.posicion.y, 12.0f, 12.0f};

        float centrox = vism.posicion.x + 6.0f; // Centro del jugador en x
        float centroy = vism.posicion.y + 6.0f; // Centro del jugador en y
        float t = (float)GetTime(); 
        float hadax = centrox + 14.0f * cos(t * 4.0f); // Movimiento oscilante
        float haday = centroy + 14.0f * sin(t * 4.0f); // Movimiento oscilante

        if (vism.tiempoescudo > 0.0f) {
            vism.tiempoescudo -= deltaTime;
        }
        if (IsKeyPressed(KEY_SPACE) && vism.tiempoataque <= 0.0f){
            vism.tiempoataque = 1.0f; // Tiempo de espera entre ataques
        }

        Rectangle hitboxespada = {0};
        if (vism.tiempoataque > 0.0f) {
            vism.tiempoataque -= deltaTime;
            // Calcular la posición de la espada basada en la dirección de mirada
            Vector2 posicionespada = Vector2Add(vism.posicion, Vector2Scale(vism.dirmirada, 14.0f));
            hitboxespada = (Rectangle){posicionespada.x, posicionespada.y, 12.0f, 12.0f};
        }
        
        for(int i=0; i<MAXENEMIGOS; i++){
            if(enemigo[i].activo){
                Vector2 dirEnemigo = Vector2Normalize(Vector2Subtract(vism.posicion, enemigo[i].posicion));
                enemigo[i].posicion = Vector2Add(enemigo[i].posicion, Vector2Scale(Vector2Normalize(dirEnemigo), enemigo[i].velocidad * deltaTime));
                float tamanoenemigo = (enemigo[i].tipo == 0) ? 12.0f : 24.0f; // Tamaño del enemigo según su tipo
                Rectangle cajaenemigo = {enemigo[i].posicion.x, enemigo[i].posicion.y, tamanoenemigo, tamanoenemigo};
                if (vism.tiempoataque > 0.0f && CheckCollisionRecs(hitboxespada, cajaenemigo)) {
                    enemigo[i].vida--; // Reduce la vida del enemigo
                    vism.tiempoataque = 0.0f; // Resetea el tiempo de ataque para evitar múltiples colisiones
                    if (enemigo[i].vida <= 0) {
                        enemigo[i].activo = false; // Desactiva el enemigo si su vida llega a 0
                        continue;
                    }
                }

            if (CheckCollisionRecs(cajavism, cajaenemigo) && vism.tiempoescudo <= 0.0f) {
                if (vism.escudo && Vector2DotProduct(vism.dirmirada, dirEnemigo) <= -0.5f) {
                    enemigo[i].posicion = Vector2Subtract(enemigo[i].posicion, Vector2Scale(Vector2Normalize(dirEnemigo), 15.0f)); // Empuja al enemigo hacia atrás
                } else {
                    // El jugador recibe daño
                    vism.vida--;
                    vism.tiempoescudo = 1.0f; // Tiempo de espera antes de poder recibir daño nuevamente
                }
            }

            if (enemigo[i].tipo > 0){
                enemigo[i].tiempoproyectil += deltaTime;
                if (enemigo[i].tiempoproyectil >= 1.5f) { // Cada 1.5 segundos dispara
                    enemigo[i].tiempoproyectil = 0.0f;

                    int cantidadBalas = (enemigo[i].tipo == 1) ? 1 : 5; // Tipo 1 dispara 1 bala, tipo 2 dispara 5 balas
                    float angulos[5] = {0.0f, -0.35f, 0.35f, -0.7f, 0.7f};
                    
                    for (int j = 0; j < cantidadBalas; j++) {
                        for (int k = 0; k < MAXPROYECTILES; k++) {
                            if (!proyectil[k].activo) {
                                proyectil[k].activo = true;
                                proyectil[k].posicion = enemigo[i].posicion;
                                Vector2 direcciongiro = Vector2Rotate(dirEnemigo, angulos[j]);
                                proyectil[k].velocidad = Vector2Scale(direcciongiro, 95.0f); // Velocidad de la bala
                                break;
                            }
                        }
                    }
                }
            }
            }
        }
        

        for(int k=0; k<MAXPROYECTILES; k++){
            if(!proyectil[k].activo) continue;
            proyectil[k].posicion = Vector2Add(proyectil[k].posicion, Vector2Scale(proyectil[k].velocidad, deltaTime));
            Rectangle cajaproyectil = {proyectil[k].posicion.x, proyectil[k].posicion.y, 4.0f, 4.0f};
            if(proyectil[k].posicion.x < 0 || proyectil[k].posicion.x > ANCHO || proyectil[k].posicion.y < 0 || 
                proyectil[k].posicion.y > ALTO){
                proyectil[k].activo = false;
            } else if(CheckCollisionRecs(cajavism, cajaproyectil)){
                proyectil[k].activo = false;
                if(!vism.escudo){
                    vism.vida--;
                    vism.tiempoescudo = 1.0f; // Tiempo de espera antes de poder recibir daño nuevamente
                }
            }
        }

        int vivos=0;
        for(int i=0; i<MAXENEMIGOS; i++){
            if(enemigo[i].activo){
                vivos++;
            }
        }

        if(vivos==0){
            for(int i=2; i<FILAS; i++){
                for(int j=0; j<COLUMNAS; j++){
                    if(mapaActual[i][j]==2){
                        mapaActual[i][j]=3;
                    }
                }
            }
        } 
        
        bool cruzandoPuerta = false;

        for (int i=0; i<FILAS; i++){
            for (int j=0; j<COLUMNAS; j++){
                if (mapaActual[i][j] == 3){
                    Rectangle cajapuerta = {j * BLOQUE, i * BLOQUE, BLOQUE, BLOQUE};
                    if (CheckCollisionRecs(cajavism, cajapuerta)){
                        cruzandoPuerta = true;
                    }
                }
            }
        }

        if(cruzandoPuerta){
            if(salaActual == 2){
                vism.vidaMax++;
                vism.vida = vism.vidaMax;
            }

            salaActual++;
            if(salaActual < 4){
                cargarsala(salaActual);
                vism.posicion = (Vector2){120.0f, 180.0f};
            }
        }

        BeginTextureMode(pantalla);
            ClearBackground(BLACK);

            for(int i=0; i<FILAS; i++){
                for(int j=0; j<COLUMNAS; j++){

                    int x = j * BLOQUE;
                    int y = i * BLOQUE;

                    if(mapaActual[i][j]==0){
                        Color piso = ColorLerp((Color){25, 25, 30, 255}, (Color){60, 110, 75, 255}, luzsala[i][j]);
                        DrawRectangle(x, y, BLOQUE, BLOQUE, piso);
                    }
                    if(mapaActual[i][j]==1){
                        DrawRectangle(x, y, BLOQUE, BLOQUE, DARKGRAY);
                    }
                    if(mapaActual[i][j]==2){
                        DrawRectangle(x, y, BLOQUE, BLOQUE, MAROON);
                    }
                    if(mapaActual[i][j]==3){
                        DrawRectangle(x, y, BLOQUE, BLOQUE, LIME);
                    }
                }
            }

            for(int i=0; i<MAXENEMIGOS; i++){
                if(enemigo[i].activo){
                    float tamanoenemigo = (enemigo[i].tipo == 0) ? 12.0f : 24.0f; // Tamaño del enemigo según su tipo
                    Color colorEnemigo = (enemigo[i].tipo == 0) ? RED : PURPLE; // Color del enemigo según su tipo
                    DrawRectangle(enemigo[i].posicion.x, enemigo[i].posicion.y, tamanoenemigo, tamanoenemigo, colorEnemigo);
                }
            }

            for(int i=0; i<MAXPROYECTILES; i++){
                if(proyectil[i].activo){
                    DrawRectangle(proyectil[i].posicion.x, proyectil[i].posicion.y, 4.0f, 4.0f, MAGENTA);
                }
            }

            DrawRectangle(vism.posicion.x, vism.posicion.y, 12.0f, 12.0f, WHITE);

            if(vism.escudo){
                DrawRectangleLines((int)vism.posicion.x -1.0f, (int)vism.posicion.y -1.0f, 14.0f, 14.0f, BLUE);
            }
            if (vism.tiempoataque > 0.0f) {
                DrawRectangleRec(hitboxespada, SKYBLUE);
            }

            DrawCircle((int)hadax, (int)haday, 2.0f, YELLOW);

            for(int i=0; i<vism.vida; i++){
                DrawRectangle(8.0f + i*14.0f, 8.0f, 10.0f, 10.0f, RED);
            }
            DrawText(TextFormat("Sala: %d/4", salaActual + 1), 8.0f, 24.0f, 10.0f, LIGHTGRAY);

        EndTextureMode();

        BeginDrawing();
            DrawTexturePro(pantalla.texture, 
                (Rectangle){0.0f, 0.0f, ANCHO, -ALTO}, 
                (Rectangle){0.0f, 0.0f, ANCHO*3, ALTO*3}, 
                (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
        EndDrawing();

}

UnloadRenderTexture(pantalla);
CloseWindow();
return 0;
}