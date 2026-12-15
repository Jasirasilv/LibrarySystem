#ifndef CONSULTOR_H
#define CONSULTOR_H

#include "Persona.h"

class Consultor : virtual public Persona {
public:
    Consultor(const std::string& nombre = "Lector");

    std::string getRol() const override;
    void atender(Biblioteca& biblioteca) override;

protected:
    void consultarCatalogo(const Biblioteca& biblioteca) const;
};

#endif
