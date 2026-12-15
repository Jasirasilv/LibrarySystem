#ifndef PRESTAMO_H
#define PRESTAMO_H

#include <string>
#include "Fecha.h"

class Prestamo {
private:
    int codigo;
    int codigoUsuario;
    int codigoLibro;
    Fecha fechaPrestamo;
    Fecha fechaLimite;
    Fecha fechaDevolucion;
    bool devuelto;
    static int prestamosActivos;

public:
    Prestamo(int codigo, int codigoUsuario, int codigoLibro, const Fecha& fechaPrestamo, int diasPermitidos = 7);
    ~Prestamo();

    int getCodigo() const;
    int getCodigoUsuario() const;
    int getCodigoLibro() const;
    Fecha getFechaLimite() const;
    bool estaActivo() const;
    std::string getEstado() const;
    int registrarDevolucion(const Fecha& fecha);
    void mostrar() const;

    static int getPrestamosActivos();
};

#endif
