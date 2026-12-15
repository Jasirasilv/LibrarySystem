#include "Entrada.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

int leerEntero(const string& mensaje, int minimo, int maximo) {
    int numero = 0;
    bool valido = false;
    while (!valido) {
        cout << mensaje;
        string linea;
        if (!getline(cin, linea)) {
            throw runtime_error("se termino la entrada de datos.");
        }
        istringstream flujo(linea);
        char sobrante;
        if (!(flujo >> numero) || (flujo >> sobrante)) {
            cout << "Error: escriba un numero entero." << endl;
        } else if (numero < minimo || numero > maximo) {
            cout << "Error: el numero debe estar entre " << minimo << " y " << maximo << "." << endl;
        } else {
            valido = true;
        }
    }
    return numero;
}

string leerTexto(const string& mensaje) {
    string texto;
    bool valido = false;
    while (!valido) {
        cout << mensaje;
        if (!getline(cin, texto)) {
            throw runtime_error("se termino la entrada de datos.");
        }
        if (texto.find_first_not_of(" \t") == string::npos) {
            cout << "Error: este dato no puede estar vacio." << endl;
        } else {
            valido = true;
        }
    }
    return texto;
}

Fecha leerFecha(const string& titulo) {
    Fecha resultado;
    bool valida = false;
    cout << titulo << endl;
    while (!valida) {
        int dia = leerEntero("Dia (1 a 31): ", 1, 31);
        int mes = leerEntero("Mes (1 a 12): ", 1, 12);
        int anio = leerEntero("Anio (2000 a 2100): ", Fecha::ANIO_MINIMO, 2100);
        try {
            resultado = Fecha(dia, mes, anio);
            valida = true;
        } catch (const invalid_argument& error) {
            cout << "Error: " << error.what() << " Intente otra vez." << endl;
        }
    }
    return resultado;
}

Fecha pedirFecha(const string& titulo) {
    Fecha hoy;
    cout << titulo << " (hoy es " << hoy << ")" << endl;
    int opcion = leerEntero("1. Usar la fecha de hoy   2. Ingresar otra fecha: ", 1, 2);
    if (opcion == 1) {
        return hoy;
    }
    return leerFecha("Ingrese la fecha:");
}
