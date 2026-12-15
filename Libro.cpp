#include "Libro.h"

using namespace std;

Libro::Libro(const DatosLibro& datos) : Publicacion(datos), Prestable() {
}

void Libro::mostrar() const {
    Publicacion::mostrar();
    Prestable::mostrar();
}

string Libro::getTipo() const {
    return "Libro";
}

string Libro::getEstado() const {
    return Prestable::getEstado();
}

bool Libro::prestar() {
    return Prestable::prestar();
}

void Libro::devolver() {
    Prestable::devolver();
}
