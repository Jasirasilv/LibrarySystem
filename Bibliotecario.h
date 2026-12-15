#ifndef BIBLIOTECARIO_H
#define BIBLIOTECARIO_H

#include "Asistente.h"
#include "Consultor.h"

class Bibliotecario : public Consultor, public Asistente {
public:
    Bibliotecario(const std::string& nombre = "Bibliotecario");

    std::string getRol() const override;
    void atender(Biblioteca& biblioteca) override;
};

#endif
