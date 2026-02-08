#include "Estadio.h"
#include <fstream>
#include <queue>
#include <utility>
#include "../../include/json.hpp"

using nlohmann::json;

namespace {
    bool validarNodoJSON(const json& data, const string& ruta, string& error) {
        if (!data.is_object()) {
            error = "Nodo en " + ruta + " no es un objeto JSON.";
            return false;
        }

        if (!data.contains("nombre") || !data["nombre"].is_string()) {
            error = "Campo 'nombre' invalido en " + ruta + ".";
            return false;
        }
        if (!data.contains("tipo") || !data["tipo"].is_string()) {
            error = "Campo 'tipo' invalido en " + ruta + ".";
            return false;
        }
        if (!data.contains("bloqueado") || !data["bloqueado"].is_boolean()) {
            error = "Campo 'bloqueado' invalido en " + ruta + ".";
            return false;
        }
        if (!data.contains("hijos") || !data["hijos"].is_array()) {
            error = "Campo 'hijos' invalido en " + ruta + ".";
            return false;
        }

        int indice = 0;
        for (const auto& hijo : data["hijos"]) {
            if (!validarNodoJSON(hijo, ruta + ".hijos[" + to_string(indice) + "]", error)) {
                return false;
            }
            indice++;
        }

        return true;
    }

    Nodo* construirNodoDesdeJSON(const json& data) {
        string nombre = data.at("nombre").get<string>();
        string tipo = data.at("tipo").get<string>();
        bool bloqueado = data.at("bloqueado").get<bool>();

        Nodo* nodo = new Nodo(nombre, tipo, bloqueado);

        for (const auto& hijoData : data.at("hijos")) {
            Nodo* hijo = construirNodoDesdeJSON(hijoData);
            nodo->agregarHijo(hijo);
        }

        return nodo;
    }

    json construirJSONDesdeNodo(const Nodo* nodo) {
        json data;
        data["nombre"] = nodo->obtenerNombre();
        data["tipo"] = nodo->obtenerTipo();
        data["bloqueado"] = nodo->estaBloqueado();
        data["hijos"] = json::array();

        for (const Nodo* hijo : nodo->obtenerHijos()) {
            data["hijos"].push_back(construirJSONDesdeNodo(hijo));
        }

        return data;
    }
}

// Constructor que deja el estadio vacio hasta cargar datos.
Estadio::Estadio() : raiz(nullptr), ultimoError("") {}

// Destructor que dispara el destructor recursivo del arbol.
Estadio::~Estadio() {
    delete raiz;
}

Nodo* Estadio::obtenerRaiz() const {
    return raiz;
}

// Inserta un hijo en un padre existente del arbol.
void Estadio::insertar(Nodo* padre, Nodo* hijo) {
    if (padre != nullptr && hijo != nullptr) {
        padre->agregarHijo(hijo);
    }
}

void Estadio::inicializarBasico() {
    delete raiz;
    raiz = new Nodo("Smart Stadium", "Estadio", false);
}

bool Estadio::estaVacio() const {
    return raiz == nullptr;
}

string Estadio::obtenerUltimoError() const {
    return ultimoError;
}

Nodo* Estadio::buscarNodoPorNombre(const string& nombre) const {
    return buscarNodoPorNombreRec(raiz, nombre);
}

bool Estadio::agregarNodo(const string& padreNombre, const string& nombreNuevo, const string& tipo, bool bloqueado) {
    if (nombreNuevo.empty() || tipo.empty()) {
        return false;
    }

    if (raiz == nullptr) {
        if (!padreNombre.empty()) {
            return false;
        }
        raiz = new Nodo(nombreNuevo, tipo, bloqueado);
        return true;
    }

    Nodo* padre = buscarNodoPorNombre(padreNombre);
    if (padre == nullptr) {
        return false;
    }

    padre->agregarHijo(new Nodo(nombreNuevo, tipo, bloqueado));
    return true;
}

Nodo* Estadio::buscarNodoPorNombreRec(Nodo* actual, const string& nombre) const {
    if (actual == nullptr) {
        return nullptr;
    }

    if (actual->obtenerNombre() == nombre) {
        return actual;
    }

    for (Nodo* hijo : actual->obtenerHijos()) {
        Nodo* encontrado = buscarNodoPorNombreRec(hijo, nombre);
        if (encontrado != nullptr) {
            return encontrado;
        }
    }

    return nullptr;
}

bool Estadio::dfsRecursivo(Nodo* actual, const string& objetivo, int& saltos, bool bloqueadoHerencia) const {
    if (actual == nullptr) {
        return false;
    }

    // Conteo de saltos por cada visita de nodo.
    saltos++;

    bool bloqueadoActual = bloqueadoHerencia || actual->estaBloqueado();

    if (actual->obtenerTipo() == "Asiento" && actual->obtenerNombre() == objetivo) {
        return !bloqueadoActual;
    }

    if (bloqueadoActual) {
        return false;
    }

    for (Nodo* hijo : actual->obtenerHijos()) {
        if (dfsRecursivo(hijo, objetivo, saltos, bloqueadoActual)) {
            return true;
        }
    }

    return false;
}

// DFS recursivo que explora hasta nivel asiento.
bool Estadio::buscarDFS(const string& asientoObjetivo, int& saltos) const {
    saltos = 0;
    return dfsRecursivo(raiz, asientoObjetivo, saltos, false);
}

// BFS usando queue para recorrer por niveles.
bool Estadio::buscarBFS(const string& asientoObjetivo, int& saltos) const {
    saltos = 0;
    if (raiz == nullptr) {
        return false;
    }

    queue<pair<Nodo*, bool>> cola;
    cola.push(make_pair(raiz, false));

    while (!cola.empty()) {
        Nodo* actual = cola.front().first;
        bool bloqueadoHerencia = cola.front().second;
        cola.pop();

        saltos++;

        bool bloqueadoActual = bloqueadoHerencia || actual->estaBloqueado();

        if (actual->obtenerTipo() == "Asiento" && actual->obtenerNombre() == asientoObjetivo) {
            return !bloqueadoActual;
        }

        if (bloqueadoActual) {
            continue;
        }

        for (Nodo* hijo : actual->obtenerHijos()) {
            cola.push(make_pair(hijo, bloqueadoActual));
        }
    }

    return false;
}

void Estadio::recolectarAsientos(Nodo* actual, vector<AsientoInfo>& asientos) const {
    if (actual == nullptr) {
        return;
    }

    if (actual->obtenerTipo() == "Asiento") {
        AsientoInfo info;
        info.nombre = actual->obtenerNombre();
        info.bloqueado = actual->estaBloqueado();
        asientos.push_back(info);
    }

    for (Nodo* hijo : actual->obtenerHijos()) {
        recolectarAsientos(hijo, asientos);
    }
}

vector<Estadio::AsientoInfo> Estadio::obtenerAsientos() const {
    vector<AsientoInfo> asientos;
    recolectarAsientos(raiz, asientos);
    return asientos;
}

void Estadio::recolectarNodosPadre(Nodo* actual, vector<Nodo*>& padres) const {
    if (actual == nullptr) {
        return;
    }

    if (actual->obtenerTipo() != "Asiento") {
        padres.push_back(actual);
    }

    for (Nodo* hijo : actual->obtenerHijos()) {
        recolectarNodosPadre(hijo, padres);
    }
}

vector<Nodo*> Estadio::obtenerNodosPadre() const {
    vector<Nodo*> padres;
    recolectarNodosPadre(raiz, padres);
    return padres;
}

// Carga el arbol desde un archivo JSON y reconstruye la jerarquia.
void Estadio::cargarDesdeJSON(const string& nombreArchivo) {
    ultimoError = "";
    ifstream entrada(nombreArchivo);
    if (!entrada.is_open()) {
        ultimoError = "No se pudo abrir el archivo para lectura.";
        return;
    }

    json data;
    try {
        entrada >> data;
    } catch (const std::exception& ex) {
        ultimoError = string("Error al parsear JSON: ") + ex.what();
        return;
    }

    string error;
    if (!validarNodoJSON(data, "raiz", error)) {
        ultimoError = string("JSON invalido: ") + error;
        return;
    }

    Nodo* nuevaRaiz = construirNodoDesdeJSON(data);
    delete raiz;
    raiz = nuevaRaiz;
}

// Guarda el arbol actual en un archivo JSON usando DFS.
void Estadio::guardarEnJSON(const string& nombreArchivo) {
    ultimoError = "";
    ofstream salida(nombreArchivo);
    if (!salida.is_open()) {
        ultimoError = "No se pudo abrir el archivo para escritura.";
        return;
    }

    if (raiz == nullptr) {
        json data;
        data["nombre"] = "Smart Stadium";
        data["tipo"] = "Estadio";
        data["bloqueado"] = false;
        data["hijos"] = json::array();
        salida << data.dump(4);
        return;
    }

    json data = construirJSONDesdeNodo(raiz);
    salida << data.dump(4);
}
