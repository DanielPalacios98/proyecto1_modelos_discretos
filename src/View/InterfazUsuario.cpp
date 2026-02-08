#include "InterfazUsuario.h"
#include <iostream>
#include <limits>

using namespace std;

void InterfazUsuario::mostrarMenu() const {
    cout << "\n--- Smart Stadium ---\n";
    cout << "0. Agregar Nivel/Elemento al Estadio\n";
    cout << "1. Visualizar estado de asientos\n";
    cout << "2. Buscar asiento (DFS)\n";
    cout << "3. Buscar asiento (BFS)\n";
    cout << "4. Comparar DFS vs BFS\n";
    cout << "5. Guardar estadio en JSON\n";
    cout << "6. Salir\n";
    cout << "Seleccione una opcion: ";
}

int InterfazUsuario::leerOpcion() const {
    int opcion = 0;
    while (!(cin >> opcion)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Opcion invalida. Intente nuevamente: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return opcion;
}

int InterfazUsuario::leerOpcionRango(int min, int max) const {
    int opcion = 0;
    while (true) {
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Opcion invalida. Intente nuevamente: ";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (opcion < min || opcion > max) {
            cout << "Opcion fuera de rango. Intente nuevamente: ";
            continue;
        }
        return opcion;
    }
}

int InterfazUsuario::leerEntero(const string& mensaje, int min, int max) const {
    cout << mensaje;
    int valor = 0;
    while (true) {
        if (!(cin >> valor)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Valor invalido. Intente nuevamente: ";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (valor < min || valor > max) {
            cout << "Valor fuera de rango. Intente nuevamente: ";
            continue;
        }
        return valor;
    }
}

string InterfazUsuario::leerTexto(const string& mensaje) const {
    cout << mensaje;
    string valor;
    getline(cin, valor);
    return valor;
}

bool InterfazUsuario::leerConfirmacion(const string& mensaje) const {
    cout << mensaje;
    string respuesta;
    getline(cin, respuesta);
    return !respuesta.empty() && (respuesta[0] == 'S' || respuesta[0] == 's');
}

void InterfazUsuario::pedirDatosNuevoNodo(string& padreNombre, string& nombreNuevo, string& tipo, bool& bloqueado) const {
    cout << "Nombre del padre (vacio para crear raiz): ";
    getline(cin, padreNombre);

    cout << "Nombre del nuevo elemento: ";
    getline(cin, nombreNuevo);

    cout << "Tipo (Zona/Seccion/Fila/Asiento/Estadio): ";
    getline(cin, tipo);

    bloqueado = leerConfirmacion("Esta bloqueado? (S/N): ");
}

void InterfazUsuario::mostrarLista(const string& titulo, const vector<string>& opciones, const string& prompt) const {
    cout << "\n--- " << titulo << " ---\n";
    for (size_t i = 0; i < opciones.size(); ++i) {
        cout << (i + 1) << ". " << opciones[i] << "\n";
    }
    cout << prompt;
}

void InterfazUsuario::mostrarPrevisualizacion(const vector<string>& lineas) const {
    cout << "\n--- Previsualizacion ---\n";
    for (const auto& linea : lineas) {
        cout << linea << "\n";
    }
}

void InterfazUsuario::mostrarMensaje(const string& mensaje) const {
    cout << mensaje << endl;
}

void InterfazUsuario::mostrarAsientos(const vector<Estadio::AsientoInfo>& asientos) const {
    if (asientos.empty()) {
        cout << "No hay asientos cargados." << endl;
        return;
    }

    for (const auto& asiento : asientos) {
        cout << asiento.nombre << " -> "
             << (asiento.bloqueado ? "Bloqueado" : "Disponible")
             << endl;
    }
}

void InterfazUsuario::mostrarResultadoBusqueda(const string& metodo, const string& objetivo, bool encontrado, int saltos) const {
    cout << metodo << " -> asiento: " << objetivo
         << ", encontrado: " << (encontrado ? "Si" : "No")
         << ", saltos: " << saltos << endl;
}
