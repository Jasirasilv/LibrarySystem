#ifndef DOCENTE_H
#define DOCENTE_H

#include "Usuario.h"

class Docente : public Usuario {
private:
    std::string departamento;

public:
    static const int DIAS_PRESTAMO = 15;

    Docente(int codigo, const std::string& nombre, const std::string& departamento = "Sin departamento");

    std::string getDepartamento() const;
    std::string getTipo() const override;
    std::string getDetalle() const override;
    int getDiasPrestamo() const override;
};

#endif
