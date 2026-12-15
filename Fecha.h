#ifndef FECHA_H
#define FECHA_H

#include <iostream>

class Fecha {
private:
    int dia;
    int mes;
    int anio;

public:
    static const int ANIO_MINIMO = 2000;

    Fecha();
    Fecha(int dia, int mes, int anio);
    Fecha(const Fecha& otra);
    Fecha& operator=(const Fecha& otra);

    int getDia() const;
    int getMes() const;
    int getAnio() const;
    int contarDias() const;
    Fecha operator+(int dias) const;

    static bool esBisiesto(int anio);
    static int diasDelMes(int mes, int anio);
    static bool esValida(int dia, int mes, int anio);

    bool operator==(const Fecha& otra) const;
    bool operator<(const Fecha& otra) const;

    friend int operator-(const Fecha& fin, const Fecha& inicio);
    friend std::ostream& operator<<(std::ostream& salida, const Fecha& fecha);
};

#endif
