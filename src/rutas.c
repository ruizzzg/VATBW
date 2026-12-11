#include "rutas.h"
#include "raylib.h"
#include <stdio.h>

const char *buscarasset(const char *nombre) {
    static char ruta[512];
    const char *bases[] = { "assets/", "", "src/assets/", "../assets/", "../src/assets/", "../../assets/" };
    int total = (int)(sizeof(bases) / sizeof(bases[0]));

    for (int i = 0; i < total; i++) {                        /* relativo a donde ejecutas */
        snprintf(ruta, sizeof(ruta), "%s%s", bases[i], nombre);
        if (FileExists(ruta)) return ruta;
    }
    for (int i = 0; i < total; i++) {                        /* relativo al ejecutable */
        snprintf(ruta, sizeof(ruta), "%s%s%s", GetApplicationDirectory(), bases[i], nombre);
        if (FileExists(ruta)) return ruta;
    }
    return NULL;
}