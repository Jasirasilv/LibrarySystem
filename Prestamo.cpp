#include "Prestamo.h"
#include <iostream>
#include <stdexcept>

using namespace std;

int Prestamo::prestamosActivos = 0;

Prestamo::Prestamo(int codigo, int codigoUsuario, int codigoLibro, const Fecha& fechaPrestamo, int diasPermitidos)
    : codigo(codigo), codigoUsuario(codigoUsuario), codigoLibro(codigoLibro), fechaPrestamo(fechaPrestamo),
      fechaLimite(fechaPrestamo + diasPermitidos), fechaDevolucion(fechaPrestamo), devuelto(false) {
    prestamosActivos++;
}

Prestamo::~Prestamo() {
    if (!devuelto) {
        prestamosActivos--;
    }
}

int Prestamo::getCodigo() const {
    return codigo;
}

int Prestamo::getCodigoUsuario() const {
    return codigoUsuario;
}

int Prestamo::getCodigoLibro() const {
    return codigoLibro;
}

Fecha Prestamo::getFechaLimite() const {
    return fechaLimite;
}

bool Prestamo::estaActivo() const {
    return !devuelto;
}

string Prestamo::getEstado() const {
    if (devuelto) {
        return "Devuelto";
    }
    return "Activo";
}

int Prestamo::registrarDevolucion(const Fecha& fecha) {
    if (fecha < fechaPrestamo) {
        throw invalid_argument("la devolucion no puede ser anterior a la fecha del prestamo.");
    }
    fechaDevolucion = fecha;
    devuelto = true;
    prestamosActivos--;
    int retraso = fecha - fechaLimite;
    if (retraso < 0) {
        retraso = 0;
    }
    return retraso;
}

void Prestamo::mostrar() const {
    cout << codigo << " | Usuario " << codigoUsuario << " | Libro " << codigoLibro
         << " | Prestamo: " << fechaPrestamo << " | Limite: " << fechaLimite << " | Devolucion: ";
    if (devuelto) {
        cout << fechaDevolucion;
    } else {
        cout << "Pendiente";
    }
    cout << " | " << getEstado() << endl;
}

int Prestamo::getPrestamosActivos() {
    return prestamosActivos;
}
