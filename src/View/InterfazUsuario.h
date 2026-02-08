#ifndef INTERFAZ_USUARIO_H
#define INTERFAZ_USUARIO_H

#include "../Model/Estadio.h"
#include <string>
#include <vector>

using namespace std;

class InterfazUsuario {
public:
    void mostrarMenu() const;
    int leerOpcion() const;
    int leerOpcionRango(int min, int max) const;
    int leerEntero(const string& mensaje, int min, int max) const;
    string leerTexto(const string& mensaje) const;
    bool leerConfirmacion(const string& mensaje) const;
    void pedirDatosNuevoNodo(string& padreNombre, string& nombreNuevo, string& tipo, bool& bloqueado) const;

    void mostrarLista(const string& titulo, const vector<string>& opciones, const string& prompt) const;
    void mostrarPrevisualizacion(const vector<string>& lineas) const;

    void mostrarMensaje(const string& mensaje) const;
    void mostrarAsientos(const vector<Estadio::AsientoInfo>& asientos) const;
    void mostrarResultadoBusqueda(const string& metodo, const string& objetivo, bool encontrado, int saltos) const;
};

#endif
