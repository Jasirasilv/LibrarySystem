#ifndef REPORTE_H
#define REPORTE_H

#include <string>
#include "Biblioteca.h"

struct Resumen {
    int disponibles;
    int prestados;
    int soloSala;
    int activos;
    int devueltos;
};

class Reporte {
private:
    static int contarPrestamos(const Biblioteca& biblioteca, int codigoUsuario, int indice);

public:
    static Resumen calcularResumen(const Biblioteca& biblioteca);
    static void librosPorEstado(const Biblioteca& biblioteca, const std::string& estado = "Disponible");
    static void prestamosPorUsuario(const Biblioteca& biblioteca);
    static void librosPorCategoria(const Biblioteca& biblioteca, const std::string& categoria);
    static void general(const Biblioteca& biblioteca);
};

#endif
