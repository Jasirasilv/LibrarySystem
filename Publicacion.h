#ifndef PUBLICACION_H
#define PUBLICACION_H

#include <string>

struct DatosLibro {
    int codigo;
    std::string titulo;
    std::string autor;
    std::string categoria;
};

class Publicacion {
private:
    int codigo;
    std::string titulo;
    std::string autor;
    std::string categoria;
    static int totalPublicaciones;

public:
    Publicacion(const DatosLibro& datos);
    virtual ~Publicacion();

    int getCodigo() const;
    std::string getTitulo() const;
    std::string getAutor() const;
    std::string getCategoria() const;

    virtual void mostrar() const;
    virtual std::string getTipo() const = 0;
    virtual std::string getEstado() const = 0;
    virtual bool prestar() = 0;
    virtual void devolver() = 0;

    static int getTotalPublicaciones();
};

#endif
