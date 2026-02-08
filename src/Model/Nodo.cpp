#include "Nodo.h"

// Constructor con lista de inicializacion para encapsular los atributos.
Nodo::Nodo(const string& nombre, const string& tipo, bool bloqueado)
    : nombre(nombre), tipo(tipo), bloqueado(bloqueado) {}

// Destructor recursivo para liberar todos los hijos dinamicos.
Nodo::~Nodo() {
    for (Nodo* hijo : hijos) {
        delete hijo;
    }
}

void Nodo::agregarHijo(Nodo* hijo) {
    hijos.push_back(hijo);
}

const vector<Nodo*>& Nodo::obtenerHijos() const {
    return hijos;
}

const string& Nodo::obtenerNombre() const {
    return nombre;
}

const string& Nodo::obtenerTipo() const {
    return tipo;
}

bool Nodo::estaBloqueado() const {
    return bloqueado;
}
