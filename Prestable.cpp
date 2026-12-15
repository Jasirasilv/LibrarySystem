#include "Prestable.h"
#include <iostream>

using namespace std;

Prestable::Prestable() : prestado(false), vecesPrestado(0) {
}

Prestable::~Prestable() {
}

bool Prestable::estaDisponible() const {
    return !prestado;
}

int Prestable::getVecesPrestado() const {
    return vecesPrestado;
}

string Prestable::getEstado() const {
    if (prestado) {
        return "Prestado";
    }
    return "Disponible";
}

bool Prestable::prestar() {
    if (prestado) {
        return false;
    }
    prestado = true;
    vecesPrestado++;
    return true;
}

void Prestable::devolver() {
    prestado = false;
}

void Prestable::mostrar() const {
    cout << " | Prestado " << vecesPrestado << " veces";
}
