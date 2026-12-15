#include "Consultor.h"
#include <iostream>
#include "Biblioteca.h"
#include "Entrada.h"

using namespace std;

Consultor::Consultor(const string& nombre) : Persona(nombre) {
}

string Consultor::getRol() const {
    return "Consultor";
}

void Consultor::consultarCatalogo(const Biblioteca& biblioteca) const {
    biblioteca.mostrarLibros();
}

void Consultor::atender(Biblioteca& biblioteca) {
    int opcion;
    saludar();
    do {
        cout << endl;
        cout << "--- CONSULTOR ---" << endl;
        cout << "1. Mostrar libros" << endl;
        cout << "2. Buscar libro" << endl;
        cout << "3. Libros por categoria" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Opcion: ", 0, 3);
        switch (opcion) {
            case 1:
                consultarCatalogo(biblioteca);
                break;
            case 2:
                biblioteca.consultarLibro();
                break;
            case 3:
                biblioteca.consultarCategoria();
                break;
        }
    } while (opcion != 0);
}
