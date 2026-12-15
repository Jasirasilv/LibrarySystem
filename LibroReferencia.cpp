#include "LibroReferencia.h"

using namespace std;

LibroReferencia::LibroReferencia(const DatosLibro& datos) : Publicacion(datos) {
}

string LibroReferencia::getTipo() const {
    return "Referencia";
}

string LibroReferencia::getEstado() const {
    return "Solo consulta en sala";
}

bool LibroReferencia::prestar() {
    return false;
}

void LibroReferencia::devolver() {
}
