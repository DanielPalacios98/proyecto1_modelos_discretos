#ifndef NODO_H
#define NODO_H

#include <string>
#include <vector>

using namespace std;

class Nodo {
private:
    string nombre;
    string tipo;
    bool bloqueado;
    vector<Nodo*> hijos;

public:
    Nodo(const string& nombre, const string& tipo, bool bloqueado = false);
    ~Nodo();

    void agregarHijo(Nodo* hijo);
    const vector<Nodo*>& obtenerHijos() const;
    const string& obtenerNombre() const;
    const string& obtenerTipo() const;
    bool estaBloqueado() const;
};

#endif
