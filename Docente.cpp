#include "Docente.h"

using namespace std;

Docente::Docente(int codigo, const string& nombre, const string& departamento)
    : Usuario(codigo, nombre), departamento(departamento) {
}

string Docente::getDepartamento() const {
    return departamento;
}

string Docente::getTipo() const {
    return "Docente";
}

string Docente::getDetalle() const {
    return departamento;
}

int Docente::getDiasPrestamo() const {
    return DIAS_PRESTAMO;
}
