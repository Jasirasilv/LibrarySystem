#include <iostream>
#include <stdexcept>
#include "Asistente.h"
#include "Biblioteca.h"
#include "Bibliotecario.h"
#include "Consultor.h"
#include "Entrada.h"

using namespace std;

int main() {
    cout << "LIBRARYSYSTEM - SISTEMA PARA LA GESTION DE UNA BIBLIOTECA" << endl;
    Bibliotecario bibliotecario("Bibliotecario");
    Asistente asistente("Asistente");
    Consultor consultor("Lector");
    try {
        Biblioteca biblioteca("LibrarySystem");
        biblioteca.agregarPersonal(&bibliotecario);
        biblioteca.agregarPersonal(&asistente);
        biblioteca.agregarPersonal(&consultor);
        int rol;
        do {
            cout << endl;
            cout << "--- MENU PRINCIPAL ---" << endl;
            cout << "1. Bibliotecario" << endl;
            cout << "2. Asistente" << endl;
            cout << "3. Consultor" << endl;
            cout << "0. Salir" << endl;
            rol = leerEntero("Opcion: ", 0, 3);
            Persona* elegido = biblioteca.getPersonal(rol - 1);
            if (elegido != nullptr) {
                elegido->atender(biblioteca);
            } else {
                cout << "Programa finalizado." << endl;
            }
        } while (rol != 0);
    } catch (const runtime_error& error) {
        cout << endl << "Programa detenido: " << error.what() << endl;
    }
    cout << "El personal sigue existiendo despues de cerrar la biblioteca: "
         << Persona::getTotalPersonas() << " personas." << endl;
    return 0;
}
