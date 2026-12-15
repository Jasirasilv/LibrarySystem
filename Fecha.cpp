#define _CRT_SECURE_NO_WARNINGS
#include "Fecha.h"
#include <ctime>
#include <iomanip>
#include <stdexcept>

using namespace std;

Fecha::Fecha() {
    time_t segundos = time(nullptr);
    tm* ahora = localtime(&segundos);
    dia = ahora->tm_mday;
    mes = ahora->tm_mon + 1;
    anio = ahora->tm_year + 1900;
}

Fecha::Fecha(int dia, int mes, int anio) {
    if (!esValida(dia, mes, anio)) {
        throw invalid_argument("esa fecha no existe en el calendario.");
    }
    this->dia = dia;
    this->mes = mes;
    this->anio = anio;
}

Fecha::Fecha(const Fecha& otra) : dia(otra.dia), mes(otra.mes), anio(otra.anio) {
}

Fecha& Fecha::operator=(const Fecha& otra) {
    dia = otra.dia;
    mes = otra.mes;
    anio = otra.anio;
    return *this;
}

int Fecha::getDia() const {
    return dia;
}

int Fecha::getMes() const {
    return mes;
}

int Fecha::getAnio() const {
    return anio;
}

int Fecha::contarDias() const {
    int total = 0;
    for (int a = ANIO_MINIMO; a < anio; a++) {
        if (esBisiesto(a)) {
            total = total + 366;
        } else {
            total = total + 365;
        }
    }
    for (int m = 1; m < mes; m++) {
        total = total + diasDelMes(m, anio);
    }
    return total + dia;
}

Fecha Fecha::operator+(int dias) const {
    Fecha resultado(*this);
    for (int i = 0; i < dias; i++) {
        resultado.dia++;
        if (resultado.dia > diasDelMes(resultado.mes, resultado.anio)) {
            resultado.dia = 1;
            resultado.mes++;
            if (resultado.mes > 12) {
                resultado.mes = 1;
                resultado.anio++;
            }
        }
    }
    return resultado;
}

bool Fecha::esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
}

int Fecha::diasDelMes(int mes, int anio) {
    int dias[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && esBisiesto(anio)) {
        return 29;
    }
    return dias[mes - 1];
}

bool Fecha::esValida(int dia, int mes, int anio) {
    if (anio < ANIO_MINIMO || mes < 1 || mes > 12) {
        return false;
    }
    return dia >= 1 && dia <= diasDelMes(mes, anio);
}

bool Fecha::operator==(const Fecha& otra) const {
    return dia == otra.dia && mes == otra.mes && anio == otra.anio;
}

bool Fecha::operator<(const Fecha& otra) const {
    return contarDias() < otra.contarDias();
}

int operator-(const Fecha& fin, const Fecha& inicio) {
    return fin.contarDias() - inicio.contarDias();
}

ostream& operator<<(ostream& salida, const Fecha& fecha) {
    salida << setfill('0') << setw(2) << fecha.dia << "/" << setw(2) << fecha.mes
           << "/" << fecha.anio << setfill(' ');
    return salida;
}
