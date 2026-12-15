#ifndef ASISTENTE_H
#define ASISTENTE_H

#include "Persona.h"

class Asistente : virtual public Persona {
public:
    Asistente(const std::string& nombre = "Asistente");

    std::string getRol() const override;
    void atender(Biblioteca& biblioteca) override;

protected:
    void atenderPrestamo(Biblioteca& biblioteca) const;
};

#endif
