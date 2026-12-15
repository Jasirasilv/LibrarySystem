#include "Reporte.h"
#include <iostream>
#include "Entrada.h"

using namespace std;

int Reporte::contarPrestamos(const Biblioteca& biblioteca, int codigoUsuario, int indice) {
    if (indice == biblioteca.prestamos.getCantidad()) {
        return 0;
    }
    int esDelUsuario = 0;
    if (biblioteca.prestamos.obtener(indice)->getCodigoUsuario() == codigoUsuario) {
        esDelUsuario = 1;
    }
    return esDelUsuario + contarPrestamos(biblioteca, codigoUsuario, indice + 1);
}

Resumen Reporte::calcularResumen(const Biblioteca& biblioteca) {
    Resumen resumen = {0, 0, 0, 0, 0};
    for (int i = 0; i < biblioteca.libros.getCantidad(); i++) {
        string estado = biblioteca.libros.obtener(i)->getEstado();
        if (estado == "Disponible") {
            resumen.disponibles++;
        } else if (estado == "Prestado") {
            resumen.prestados++;
        } else {
            resumen.soloSala++;
        }
    }
    for (int i = 0; i < biblioteca.prestamos.getCantidad(); i++) {
        if (biblioteca.prestamos.obtener(i)->estaActivo()) {
            resumen.activos++;
        } else {
            resumen.devueltos++;
        }
    }
    return resumen;
}

void Reporte::librosPorEstado(const Biblioteca& biblioteca, const string& estado) {
    for (int i = 0; i < biblioteca.libros.getCantidad(); i++) {
        Publicacion* libro = biblioteca.libros.obtener(i);
        if (libro->getEstado() == estado) {
            libro->mostrar();
            cout << endl;
        }
    }
}

void Reporte::prestamosPorUsuario(const Biblioteca& biblioteca) {
    for (int i = 0; i < biblioteca.usuarios.getCantidad(); i++) {
        Usuario* usuario = biblioteca.usuarios.obtener(i);
        int cantidad = contarPrestamos(biblioteca, usuario->getCodigo(), 0);
        if (cantidad > 0) {
            cout << usuario->getCodigo() << " | " << usuario->getNombre() << " | Prestamos: " << cantidad << endl;
        }
    }
}

void Reporte::librosPorCategoria(const Biblioteca& biblioteca, const string& categoria) {
    int encontrados = 0;
    for (int i = 0; i < biblioteca.libros.getCantidad(); i++) {
        Publicacion* libro = biblioteca.libros.obtener(i);
        if (libro->getCategoria() == categoria) {
            libro->mostrar();
            cout << endl;
            encontrados++;
        }
    }
    if (encontrados == 0) {
        cout << "No hay libros en esa categoria." << endl;
    }
}

void Reporte::general(const Biblioteca& biblioteca) {
    Resumen resumen = calcularResumen(biblioteca);
    cout << "--- Libros disponibles (" << resumen.disponibles << ") ---" << endl;
    librosPorEstado(biblioteca);
    cout << "--- Libros prestados (" << resumen.prestados << ") ---" << endl;
    librosPorEstado(biblioteca, "Prestado");
    cout << "--- Libros de consulta en sala (" << resumen.soloSala << ") ---" << endl;
    librosPorEstado(biblioteca, "Solo consulta en sala");
    cout << "--- Prestamos registrados (activos: " << resumen.activos << ", devueltos: " << resumen.devueltos << ") ---" << endl;
    biblioteca.mostrarPrestamos();
    cout << "--- Usuarios con prestamos ---" << endl;
    prestamosPorUsuario(biblioteca);
    cout << "--- Libros por categoria ---" << endl;
    librosPorCategoria(biblioteca, leerTexto("Categoria a consultar: "));
}
