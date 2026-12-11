# Vism and The Black World — Proyecto Final de Graficación por Computadora

Videojuego 2D/3D desarrollado en C que integra modelado jerárquico articulado, rostro 3D paramétrico con morphing y grafo de adyacencia, iluminación compuesta con dos fuentes de luz y cinemática de introducción por keyframes.

#Debe compilar en la carpeta src 

## Dependencias y Compilación (Linux / Ubuntu)
```bash
sudo apt install libraylib-dev build-essential
gcc *.c -o vatbw -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./vatbw_game

