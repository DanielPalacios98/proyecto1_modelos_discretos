@echo off
setlocal

echo Compilando Smart Stadium...

g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -Isrc/Model -Isrc/View -Isrc/Controller -o SmartStadium.exe main.cpp src/Model/Estadio.cpp src/Model/Nodo.cpp src/View/InterfazUsuario.cpp src/Controller/ControladorEstadio.cpp
if errorlevel 1 (
    echo.
    echo Error de compilacion.
    pause
    exit /b 1
)

echo.
echo Compilacion exitosa. Ejecutable: SmartStadium.exe
pause
