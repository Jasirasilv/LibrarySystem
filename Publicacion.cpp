#include "Publicacion.h"
#include <iostream>

using namespace std;

int Publicacion::totalPublicaciones = 0;

Publicacion::Publicacion(const DatosLibro& datos)
    : codigo(datos.codigo), titulo(datos.titulo), autor(datos.autor), categoria(datos.categoria) {
    totalPublicaciones++;
}

Publicacion::~Publicacion() {
    totalPublicaciones--;
}

int Publicacion::getCodigo() const {
    return codigo;
}

string Publicacion::getTitulo() const {
    return titulo;
}

string Publicacion::getAutor() const {
    return autor;
}

string Publicacion::getCategoria() const {
    return categoria;
}

void Publicacion::mostrar() const {
    cout << codigo << " | " << titulo << " | " << autor << " | " << categoria << " | "
         << getTipo() << " | " << getEstado();
}

int Publicacion::getTotalPublicaciones() {
    return totalPublicaciones;
}
