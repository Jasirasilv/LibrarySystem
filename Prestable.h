#ifndef PRESTABLE_H
#define PRESTABLE_H

#include <string>

class Prestable {
private:
    bool prestado;
    int vecesPrestado;

public:
    Prestable();
    virtual ~Prestable();

    bool estaDisponible() const;
    int getVecesPrestado() const;
    std::string getEstado() const;
    bool prestar();
    void devolver();
    void mostrar() const;
};

#endif
