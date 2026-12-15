#ifndef PERSONA_H
#define PERSONA_H

#include <string>

class Biblioteca;

class Persona {
private:
    static int totalPersonas;

protected:
    std::string nombre;

public:
    Persona(const std::string& nombre = "Sin nombre");
    virtual ~Persona();

    std::string getNombre() const;
    void saludar() const;

    virtual std::string getRol() const = 0;
    virtual void atender(Biblioteca& biblioteca) = 0;

    static int getTotalPersonas();
};

#endif
