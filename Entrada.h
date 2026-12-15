#ifndef ENTRADA_H
#define ENTRADA_H

#include <string>
#include "Fecha.h"

int leerEntero(const std::string& mensaje, int minimo, int maximo = 999999);
std::string leerTexto(const std::string& mensaje);
Fecha leerFecha(const std::string& titulo);
Fecha pedirFecha(const std::string& titulo);

#endif
