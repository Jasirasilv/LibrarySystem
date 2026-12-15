#ifndef USUARIO_H
#define USUARIO_H

#include <string>

class Usuario {
private:
    int codigo;
    std::string nombre;
    static int usuariosRegistrados;

public:
    Usuario(int codigo, const std::string& nombre);
    virtual ~Usuario();

    int getCodigo() const;
    std::string getNombre() const;
    void mostrar() const;

    virtual std::string getTipo() const = 0;
    virtual std::string getDetalle() const = 0;
    virtual int getDiasPrestamo() const = 0;

    static int getUsuariosRegistrados();
};

#endif
