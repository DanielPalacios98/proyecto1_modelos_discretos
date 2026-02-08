#include "src/Controller/ControladorEstadio.h"

using namespace std;

int main() {
     ControladorEstadio controlador("estadio.json");
     controlador.iniciar();
     return 0;
}
