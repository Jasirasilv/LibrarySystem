#ifndef LIBRO_H
#define LIBRO_H

#include "Prestable.h"
#include "Publicacion.h"

class Libro : public Publicacion, public Prestable {
public:
    Libro(const DatosLibro& datos);

    void mostrar() const override;
    std::string getTipo() const override;
    std::string getEstado() const override;
    bool prestar() override;
    void devolver() override;
};

#endif
