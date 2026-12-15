#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include <string>
#include "Coleccion.h"
#include "Prestamo.h"
#include "Publicacion.h"
#include "Usuario.h"

class Persona;

class Biblioteca {
public:
    static const int MAX_PERSONAL = 3;

private:
    std::string nombre;
    Coleccion<Usuario> usuarios;
    Coleccion<Publicacion> libros;
    Coleccion<Prestamo> prestamos;
    Persona* personal[MAX_PERSONAL];
    int cantidadPersonal;

public:
    Biblioteca(const std::string& nombre);
    ~Biblioteca();

    std::string getNombre() const;

    bool agregarPersonal(Persona* persona);
    Persona* getPersonal(int indice) const;
    int getCantidadPersonal() const;

    Usuario* buscarUsuario(int codigo) const;
    Publicacion* buscarLibro(int codigo) const;
    Publicacion* buscarLibro(const std::string& titulo) const;

    void registrarUsuario();
    void registrarLibro();
    void mostrarUsuarios() const;
    void mostrarLibros() const;
    void consultarLibro() const;
    void registrarPrestamo();
    void registrarDevolucion();
    void mostrarPrestamos() const;
    void mostrarReportes() const;
    void consultarCategoria() const;
    void mostrarEstadisticas() const;

    friend class Reporte;
};

#endif
