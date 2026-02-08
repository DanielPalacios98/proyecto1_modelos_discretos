#ifndef CONTROLADOR_ESTADIO_H
#define CONTROLADOR_ESTADIO_H

#include "../Model/Estadio.h"
#include "../View/InterfazUsuario.h"
#include <string>

using namespace std;

class ControladorEstadio {
private:
    Estadio modelo;
    InterfazUsuario vista;
    string archivo;

    bool archivoExiste(const string& nombreArchivo) const;
    void cargarInicial();
    void ejecutarMenu();

    void mostrarEstado();
    void agregarNodo();
    void buscarDFS();
    void buscarBFS();
    void compararBusquedas();
    void guardar();

public:
    ControladorEstadio(const string& archivo);
    void iniciar();
};

#endif
