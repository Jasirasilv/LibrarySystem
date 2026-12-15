#include "Estudiante.h"

using namespace std;

Estudiante::Estudiante(int codigo, const string& nombre, const string& carrera)
    : Usuario(codigo, nombre), carrera(carrera) {
}

string Estudiante::getCarrera() const {
    return carrera;
}

string Estudiante::getTipo() const {
    return "Estudiante";
}

string Estudiante::getDetalle() const {
    return carrera;
}

int Estudiante::getDiasPrestamo() const {
    return DIAS_PRESTAMO;
}
