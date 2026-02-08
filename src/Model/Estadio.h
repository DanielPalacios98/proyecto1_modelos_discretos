#ifndef ESTADIO_H
#define ESTADIO_H

#include "Nodo.h"
#include <queue>
#include <vector>

using namespace std;

class Estadio {
public:
    struct AsientoInfo {
        string nombre;
        bool bloqueado;
    };

private:
    Nodo* raiz;
    string ultimoError;

    Nodo* buscarNodoPorNombreRec(Nodo* actual, const string& nombre) const;
    bool dfsRecursivo(Nodo* actual, const string& objetivo, int& saltos, bool bloqueadoHerencia) const;
    void recolectarAsientos(Nodo* actual, vector<AsientoInfo>& asientos) const;
    void recolectarNodosPadre(Nodo* actual, vector<Nodo*>& padres) const;

public:
    Estadio();
    ~Estadio();

    Nodo* obtenerRaiz() const;
    void insertar(Nodo* padre, Nodo* hijo);
    void inicializarBasico();
    bool estaVacio() const;
    string obtenerUltimoError() const;

    Nodo* buscarNodoPorNombre(const string& nombre) const;
    bool agregarNodo(const string& padreNombre, const string& nombreNuevo, const string& tipo, bool bloqueado);

    bool buscarDFS(const string& asientoObjetivo, int& saltos) const;
    bool buscarBFS(const string& asientoObjetivo, int& saltos) const;

    vector<AsientoInfo> obtenerAsientos() const;
    vector<Nodo*> obtenerNodosPadre() const;

    void cargarDesdeJSON(const string& nombreArchivo);
    void guardarEnJSON(const string& nombreArchivo);
};

#endif
