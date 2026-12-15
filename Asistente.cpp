#include "Asistente.h"
#include <iostream>
#include "Biblioteca.h"
#include "Entrada.h"

using namespace std;

Asistente::Asistente(const string& nombre) : Persona(nombre) {
}

string Asistente::getRol() const {
    return "Asistente";
}

void Asistente::atenderPrestamo(Biblioteca& biblioteca) const {
    biblioteca.registrarPrestamo();
}

void Asistente::atender(Biblioteca& biblioteca) {
    int opcion;
    saludar();
    do {
        cout << endl;
        cout << "--- ASISTENTE ---" << endl;
        cout << "1. Registrar prestamo" << endl;
        cout << "2. Registrar devolucion" << endl;
        cout << "3. Mostrar prestamos" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Opcion: ", 0, 3);
        switch (opcion) {
            case 1:
                atenderPrestamo(biblioteca);
                break;
            case 2:
                biblioteca.registrarDevolucion();
                break;
            case 3:
                biblioteca.mostrarPrestamos();
                break;
        }
    } while (opcion != 0);
}
