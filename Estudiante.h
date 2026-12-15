#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include "Usuario.h"

class Estudiante : public Usuario {
private:
    std::string carrera;

public:
    static const int DIAS_PRESTAMO = 7;

    Estudiante(int codigo, const std::string& nombre, const std::string& carrera = "Sin carrera");

    std::string getCarrera() const;
    std::string getTipo() const override;
    std::string getDetalle() const override;
    int getDiasPrestamo() const override;
};

#endif
