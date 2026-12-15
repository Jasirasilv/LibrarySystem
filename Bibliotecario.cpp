#include "Bibliotecario.h"
#include <iostream>
#include "Biblioteca.h"
#include "Entrada.h"

using namespace std;

Bibliotecario::Bibliotecario(const string& nombre) : Persona(nombre), Consultor(nombre), Asistente(nombre) {
}

string Bibliotecario::getRol() const {
    return "Bibliotecario";
}

void Bibliotecario::atender(Biblioteca& biblioteca) {
    int opcion;
    saludar();
    do {
        cout << endl;
        cout << "--- BIBLIOTECARIO ---" << endl;
        cout << "1. Registrar usuario" << endl;
        cout << "2. Registrar libro" << endl;
        cout << "3. Mostrar usuarios" << endl;
        cout << "4. Mostrar libros" << endl;
        cout << "5. Buscar libro" << endl;
        cout << "6. Registrar prestamo" << endl;
        cout << "7. Registrar devolucion" << endl;
        cout << "8. Mostrar prestamos" << endl;
        cout << "9. Mostrar reportes" << endl;
        cout << "10. Estadisticas" << endl;
        cout << "0. Volver" << endl;
        opcion = leerEntero("Opcion: ", 0, 10);
        switch (opcion) {
            case 1:
                biblioteca.registrarUsuario();
                break;
            case 2:
                biblioteca.registrarLibro();
                break;
            case 3:
                biblioteca.mostrarUsuarios();
                break;
            case 4:
                consultarCatalogo(biblioteca);
                break;
            case 5:
                biblioteca.consultarLibro();
                break;
            case 6:
                atenderPrestamo(biblioteca);
                break;
            case 7:
                biblioteca.registrarDevolucion();
                break;
            case 8:
                biblioteca.mostrarPrestamos();
                break;
            case 9:
                biblioteca.mostrarReportes();
                break;
            case 10:
                biblioteca.mostrarEstadisticas();
                break;
            case 0:
                cout << "Volviendo al menu principal." << endl;
                break;
        }
    } while (opcion != 0);
}
