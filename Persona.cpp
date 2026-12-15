#include "Persona.h"
#include <iostream>

using namespace std;

int Persona::totalPersonas = 0;

Persona::Persona(const string& nombre) : nombre(nombre) {
    totalPersonas++;
}

Persona::~Persona() {
    totalPersonas--;
}

string Persona::getNombre() const {
    return nombre;
}

void Persona::saludar() const {
    cout << endl << "Bienvenido(a), " << nombre << " [" << getRol() << "]" << endl;
}

int Persona::getTotalPersonas() {
    return totalPersonas;
}
