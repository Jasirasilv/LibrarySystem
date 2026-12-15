#ifndef COLECCION_H
#define COLECCION_H

#include <stdexcept>

template <typename T>
class Coleccion {
public:
    static const int MAXIMO = 10;

private:
    T* elementos[MAXIMO];
    int cantidad;

    int busquedaBinaria(int codigo, int inicio, int fin) const {
        if (inicio > fin) {
            return -1;
        }
        int medio = (inicio + fin) / 2;
        if (elementos[medio]->getCodigo() == codigo) {
            return medio;
        }
        if (codigo < elementos[medio]->getCodigo()) {
            return busquedaBinaria(codigo, inicio, medio - 1);
        }
        return busquedaBinaria(codigo, medio + 1, fin);
    }

public:
    Coleccion() : cantidad(0) {
        for (int i = 0; i < MAXIMO; i++) {
            elementos[i] = nullptr;
        }
    }

    ~Coleccion() {
        for (int i = 0; i < cantidad; i++) {
            delete elementos[i];
            elementos[i] = nullptr;
        }
    }

    Coleccion(const Coleccion& otra) = delete;
    Coleccion& operator=(const Coleccion& otra) = delete;

    bool estaLlena() const {
        return cantidad == MAXIMO;
    }

    bool estaVacia() const {
        return cantidad == 0;
    }

    int getCantidad() const {
        return cantidad;
    }

    bool agregar(T* nuevo) {
        if (estaLlena() || nuevo == nullptr || buscar(nuevo->getCodigo()) != nullptr) {
            return false;
        }
        int i = cantidad - 1;
        while (i >= 0 && elementos[i]->getCodigo() > nuevo->getCodigo()) {
            elementos[i + 1] = elementos[i];
            i--;
        }
        elementos[i + 1] = nuevo;
        cantidad++;
        return true;
    }

    T* buscar(int codigo) const {
        int posicion = busquedaBinaria(codigo, 0, cantidad - 1);
        if (posicion == -1) {
            return nullptr;
        }
        return elementos[posicion];
    }

    T* obtener(int indice) const {
        if (indice < 0 || indice >= cantidad) {
            throw std::out_of_range("indice fuera de la coleccion.");
        }
        return elementos[indice];
    }
};

#endif
