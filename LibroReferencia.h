#ifndef LIBRO_REFERENCIA_H
#define LIBRO_REFERENCIA_H

#include "Publicacion.h"

class LibroReferencia : public Publicacion {
public:
    LibroReferencia(const DatosLibro& datos);

    std::string getTipo() const override;
    std::string getEstado() const override;
    bool prestar() override;
    void devolver() override;
};

#endif
