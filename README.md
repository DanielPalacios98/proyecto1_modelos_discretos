# Smart Stadium

## Descripcion
Sistema de exploracion jerarquica basado en un arbol N-ario para modelar un estadio con niveles: Estadio, Zona, Seccion, Fila y Asiento. Incluye busquedas DFS y BFS, y persistencia en JSON para cargar y guardar la estructura completa.

## Estructura de archivos
- src/Model/Nodo.h / Nodo.cpp: Modelo de nodo con hijos dinamicos y destructor recursivo.
- src/Model/Estadio.h / Estadio.cpp: Modelo del arbol, DFS/BFS y persistencia JSON.
- src/View/InterfazUsuario.h / InterfazUsuario.cpp: Vista para consola (menu y salida).
- src/Controller/ControladorEstadio.h / ControladorEstadio.cpp: Controlador MVC que coordina el flujo.
- main.cpp: Punto de entrada, instancia el controlador.
- include/json.hpp: Libreria nlohmann/json (incluida en el proyecto).
- estadio.json: Archivo de datos del arbol.

## Compilacion (g++)
Desde la carpeta del proyecto:

```bash
g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -Isrc/Model -Isrc/View -Isrc/Controller -o SmartStadium.exe main.cpp src/Model/Estadio.cpp src/Model/Nodo.cpp src/View/InterfazUsuario.cpp src/Controller/ControladorEstadio.cpp
```

## Por que DFS, BFS y MVC
- DFS: Explora en profundidad y es ideal para encontrar un asiento recorriendo ramas completas.
- BFS: Recorre por niveles, util para comparar saltos y visualizar exploracion por capas.
- MVC: Separa responsabilidades para mantener el modelo sin dependencias de entrada/salida y facilitar mantenimiento.
