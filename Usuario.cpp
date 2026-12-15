#include "Usuario.h"
#include <iostream>

using namespace std;

int Usuario::usuariosRegistrados = 0;

Usuario::Usuario(int codigo, const string& nombre) : codigo(codigo), nombre(nombre) {
    usuariosRegistrados++;
}

Usuario::~Usuario() {
    usuariosRegistrados--;
}

int Usuario::getCodigo() const {
    return codigo;
}

string Usuario::getNombre() const {
    return nombre;
}

void Usuario::mostrar() const {
    cout << codigo << " | " << nombre << " | " << getTipo() << " | " << getDetalle()
         << " | Prestamo por " << getDiasPrestamo() << " dias" << endl;
}

int Usuario::getUsuariosRegistrados() {
    return usuariosRegistrados;
}
