#include "ControladorEstadio.h"
#include <fstream>
#include <vector>

using namespace std;

namespace {
    string etiquetaNodo(const Nodo* nodo) {
        if (nodo == nullptr) {
            return "";
        }

        if (nodo->obtenerTipo() == "Estadio") {
            return "Estadio (Raiz): " + nodo->obtenerNombre();
        }

        return nodo->obtenerTipo() + ": " + nodo->obtenerNombre();
    }

    vector<string> tiposPermitidos(const string& tipoPadre) {
        if (tipoPadre == "Estadio") {
            return {"Zona"};
        }
        if (tipoPadre == "Zona") {
            return {"Seccion"};
        }
        if (tipoPadre == "Seccion") {
            return {"Fila"};
        }
        if (tipoPadre == "Fila") {
            return {"Asiento"};
        }
        return {};
    }
}

ControladorEstadio::ControladorEstadio(const string& archivo) : archivo(archivo) {}

bool ControladorEstadio::archivoExiste(const string& nombreArchivo) const {
    ifstream archivoEntrada(nombreArchivo);
    return archivoEntrada.good();
}

void ControladorEstadio::cargarInicial() {
    if (archivoExiste(archivo)) {
        modelo.cargarDesdeJSON(archivo);
        if (!modelo.obtenerUltimoError().empty()) {
            vista.mostrarMensaje("Error al cargar JSON: " + modelo.obtenerUltimoError());
        }
        return;
    }

    bool crearBasico = vista.leerConfirmacion("No se encontro estadio.json. Crear uno basico (solo raiz)? (S/N): ");
    if (crearBasico) {
        modelo.inicializarBasico();
        modelo.guardarEnJSON(archivo);
        if (!modelo.obtenerUltimoError().empty()) {
            vista.mostrarMensaje("Error al guardar JSON: " + modelo.obtenerUltimoError());
            return;
        }
        modelo.cargarDesdeJSON(archivo);
        if (!modelo.obtenerUltimoError().empty()) {
            vista.mostrarMensaje("Error al cargar JSON: " + modelo.obtenerUltimoError());
            return;
        }
        vista.mostrarMensaje("Archivo creado y cargado exitosamente.");
    } else {
        vista.mostrarMensaje("Estadio iniciado vacio.");
    }
}

void ControladorEstadio::ejecutarMenu() {
    bool salir = false;
    while (!salir) {
        vista.mostrarMenu();
        int opcion = vista.leerOpcion();

        switch (opcion) {
        case 0:
            agregarNodo();
            break;
        case 1:
            mostrarEstado();
            break;
        case 2:
            buscarDFS();
            break;
        case 3:
            buscarBFS();
            break;
        case 4:
            compararBusquedas();
            break;
        case 5:
            guardar();
            break;
        case 6:
            salir = true;
            break;
        default:
            vista.mostrarMensaje("Opcion fuera de rango. Intente nuevamente.");
            break;
        }
    }
}

void ControladorEstadio::mostrarEstado() {
    if (modelo.estaVacio()) {
        vista.mostrarMensaje("Estadio vacio. Cargue o cree un JSON valido.");
        return;
    }

    vista.mostrarMensaje("\nEstado de asientos:");
    vista.mostrarAsientos(modelo.obtenerAsientos());
}

void ControladorEstadio::agregarNodo() {
    if (modelo.estaVacio()) {
        bool crearRaiz = vista.leerConfirmacion("Estadio vacio. Crear raiz (Estadio)? (S/N): ");
        if (!crearRaiz) {
            return;
        }

        string nombre = vista.leerTexto("Nombre del estadio: ");
        if (nombre.empty()) {
            nombre = "Smart Stadium";
        }
        bool bloqueado = vista.leerConfirmacion("Esta bloqueado? (S/N): ");

        bool agregado = modelo.agregarNodo("", nombre, "Estadio", bloqueado);
        if (!agregado) {
            vista.mostrarMensaje("No se pudo crear la raiz del estadio.");
            return;
        }

        modelo.guardarEnJSON(archivo);
        if (!modelo.obtenerUltimoError().empty()) {
            vista.mostrarMensaje("Error al guardar JSON: " + modelo.obtenerUltimoError());
            return;
        }

        vista.mostrarMensaje("Estadio creado y guardado correctamente.");
        return;
    }

    vector<Nodo*> padres = modelo.obtenerNodosPadre();
    if (padres.empty()) {
        vista.mostrarMensaje("No hay nodos disponibles para agregar elementos.");
        return;
    }

    vector<string> opcionesPadre;
    for (const auto* padre : padres) {
        opcionesPadre.push_back(etiquetaNodo(padre));
    }

    vista.mostrarLista("Configuracion del Estadio", opcionesPadre, "Seleccione una opcion: ");
    int indicePadre = vista.leerOpcionRango(1, static_cast<int>(opcionesPadre.size()));
    Nodo* padreSeleccionado = padres[static_cast<size_t>(indicePadre - 1)];

    vector<string> tipos = tiposPermitidos(padreSeleccionado->obtenerTipo());
    if (tipos.empty()) {
        vista.mostrarMensaje("El nodo seleccionado no permite agregar hijos.");
        return;
    }

    string tipoSeleccionado;
    if (tipos.size() == 1) {
        tipoSeleccionado = tipos.front();
    } else {
        vista.mostrarLista("Tipo de elemento", tipos, "Seleccione: ");
        int indiceTipo = vista.leerOpcionRango(1, static_cast<int>(tipos.size()));
        tipoSeleccionado = tipos[static_cast<size_t>(indiceTipo - 1)];
    }

    vector<string> previsualizacion;
    bool bloqueado = false;

    if (tipoSeleccionado == "Zona") {
        string nombreZona = vista.leerTexto("Nombre de la nueva Zona: ");
        if (nombreZona.empty()) {
            nombreZona = "Zona";
        }
        bloqueado = vista.leerConfirmacion("Esta bloqueada la Zona? (S/N): ");
        int cantidadSecciones = vista.leerEntero("Cuantas Secciones desea crear?: ", 1, 200);
        int filasPorSeccion = vista.leerEntero("Cuantas Filas por Seccion?: ", 1, 200);

        previsualizacion.push_back("Zona: " + nombreZona);
        for (int s = 1; s <= cantidadSecciones; ++s) {
            previsualizacion.push_back("  Seccion " + to_string(s));
            for (int f = 1; f <= filasPorSeccion; ++f) {
                previsualizacion.push_back("    Fila " + to_string(f));
            }
        }

        vista.mostrarPrevisualizacion(previsualizacion);
        if (!vista.leerConfirmacion("Confirmar creacion? (S/N): ")) {
            return;
        }

        Nodo* zona = new Nodo(nombreZona, "Zona", bloqueado);
        modelo.insertar(padreSeleccionado, zona);
        for (int s = 1; s <= cantidadSecciones; ++s) {
            Nodo* seccion = new Nodo("Seccion " + to_string(s), "Seccion", false);
            modelo.insertar(zona, seccion);
            for (int f = 1; f <= filasPorSeccion; ++f) {
                Nodo* fila = new Nodo("Fila " + to_string(f), "Fila", false);
                modelo.insertar(seccion, fila);
            }
        }
    } else if (tipoSeleccionado == "Seccion") {
        string nombreSeccion = vista.leerTexto("Nombre de la nueva Seccion: ");
        if (nombreSeccion.empty()) {
            nombreSeccion = "Seccion";
        }
        bloqueado = vista.leerConfirmacion("Esta bloqueada la Seccion? (S/N): ");
        int filas = vista.leerEntero("Cuantas Filas desea crear?: ", 1, 200);

        previsualizacion.push_back("Seccion: " + nombreSeccion);
        for (int f = 1; f <= filas; ++f) {
            previsualizacion.push_back("  Fila " + to_string(f));
        }

        vista.mostrarPrevisualizacion(previsualizacion);
        if (!vista.leerConfirmacion("Confirmar creacion? (S/N): ")) {
            return;
        }

        Nodo* seccion = new Nodo(nombreSeccion, "Seccion", bloqueado);
        modelo.insertar(padreSeleccionado, seccion);
        for (int f = 1; f <= filas; ++f) {
            Nodo* fila = new Nodo("Fila " + to_string(f), "Fila", false);
            modelo.insertar(seccion, fila);
        }
    } else if (tipoSeleccionado == "Fila") {
        string nombreFila = vista.leerTexto("Nombre de la nueva Fila: ");
        if (nombreFila.empty()) {
            nombreFila = "Fila";
        }
        bloqueado = vista.leerConfirmacion("Esta bloqueada la Fila? (S/N): ");
        int asientos = vista.leerEntero("Cuantos Asientos desea crear?: ", 1, 400);

        previsualizacion.push_back("Fila: " + nombreFila);
        for (int a = 1; a <= asientos; ++a) {
            previsualizacion.push_back("  Asiento " + to_string(a));
        }

        vista.mostrarPrevisualizacion(previsualizacion);
        if (!vista.leerConfirmacion("Confirmar creacion? (S/N): ")) {
            return;
        }

        Nodo* fila = new Nodo(nombreFila, "Fila", bloqueado);
        modelo.insertar(padreSeleccionado, fila);
        for (int a = 1; a <= asientos; ++a) {
            Nodo* asiento = new Nodo("Asiento " + to_string(a), "Asiento", false);
            modelo.insertar(fila, asiento);
        }
    } else if (tipoSeleccionado == "Asiento") {
        string nombreAsiento = vista.leerTexto("Nombre del nuevo Asiento: ");
        if (nombreAsiento.empty()) {
            nombreAsiento = "Asiento";
        }
        bloqueado = vista.leerConfirmacion("Esta bloqueado el Asiento? (S/N): ");

        previsualizacion.push_back("Asiento: " + nombreAsiento + (bloqueado ? " (Bloqueado)" : " (Disponible)"));
        vista.mostrarPrevisualizacion(previsualizacion);
        if (!vista.leerConfirmacion("Confirmar creacion? (S/N): ")) {
            return;
        }

        Nodo* asiento = new Nodo(nombreAsiento, "Asiento", bloqueado);
        modelo.insertar(padreSeleccionado, asiento);
    } else {
        vista.mostrarMensaje("Tipo no soportado.");
        return;
    }

    modelo.guardarEnJSON(archivo);
    if (!modelo.obtenerUltimoError().empty()) {
        vista.mostrarMensaje("Error al guardar JSON: " + modelo.obtenerUltimoError());
        return;
    }

    vista.mostrarMensaje("Nodo agregado y guardado correctamente.");
}

void ControladorEstadio::buscarDFS() {
    if (modelo.estaVacio()) {
        vista.mostrarMensaje("Estadio vacio. Cargue o cree un JSON valido.");
        return;
    }

    string objetivo = vista.leerTexto("Ingrese asiento (ej: A1-1): ");
    int saltos = 0;
    bool encontrado = modelo.buscarDFS(objetivo, saltos);
    vista.mostrarResultadoBusqueda("DFS", objetivo, encontrado, saltos);
}

void ControladorEstadio::buscarBFS() {
    if (modelo.estaVacio()) {
        vista.mostrarMensaje("Estadio vacio. Cargue o cree un JSON valido.");
        return;
    }

    string objetivo = vista.leerTexto("Ingrese asiento (ej: A1-1): ");
    int saltos = 0;
    bool encontrado = modelo.buscarBFS(objetivo, saltos);
    vista.mostrarResultadoBusqueda("BFS", objetivo, encontrado, saltos);
}

void ControladorEstadio::compararBusquedas() {
    if (modelo.estaVacio()) {
        vista.mostrarMensaje("Estadio vacio. Cargue o cree un JSON valido.");
        return;
    }

    string objetivo = vista.leerTexto("Ingrese asiento (ej: A1-1): ");
    int saltosDFS = 0;
    int saltosBFS = 0;
    bool encontradoDFS = modelo.buscarDFS(objetivo, saltosDFS);
    bool encontradoBFS = modelo.buscarBFS(objetivo, saltosBFS);

    vista.mostrarMensaje("\nComparacion de busquedas:");
    vista.mostrarResultadoBusqueda("DFS", objetivo, encontradoDFS, saltosDFS);
    vista.mostrarResultadoBusqueda("BFS", objetivo, encontradoBFS, saltosBFS);
}

void ControladorEstadio::guardar() {
    modelo.guardarEnJSON(archivo);
    if (!modelo.obtenerUltimoError().empty()) {
        vista.mostrarMensaje("Error al guardar JSON: " + modelo.obtenerUltimoError());
        return;
    }
    vista.mostrarMensaje("Estadio guardado en " + archivo);
}

void ControladorEstadio::iniciar() {
    cargarInicial();
    ejecutarMenu();
}
