#include "Biblioteca.h"
#include <iostream>
#include <stdexcept>
#include "Docente.h"
#include "Entrada.h"
#include "Estudiante.h"
#include "Libro.h"
#include "LibroReferencia.h"
#include "Persona.h"
#include "Reporte.h"

using namespace std;

Biblioteca::Biblioteca(const string& nombre) : nombre(nombre), cantidadPersonal(0) {
    for (int i = 0; i < MAX_PERSONAL; i++) {
        personal[i] = nullptr;
    }
    cout << "Biblioteca \"" << nombre << "\" abierta." << endl;
}

Biblioteca::~Biblioteca() {
    cout << "Cerrando la biblioteca \"" << nombre << "\". Se liberan de la memoria " << usuarios.getCantidad()
         << " usuarios, " << libros.getCantidad() << " libros y " << prestamos.getCantidad() << " prestamos." << endl;
    cout << "Su personal (" << cantidadPersonal << " personas) no se destruye: la biblioteca no es su duena." << endl;
}

string Biblioteca::getNombre() const {
    return nombre;
}

bool Biblioteca::agregarPersonal(Persona* persona) {
    if (persona == nullptr || cantidadPersonal == MAX_PERSONAL) {
        return false;
    }
    personal[cantidadPersonal] = persona;
    cantidadPersonal++;
    return true;
}

Persona* Biblioteca::getPersonal(int indice) const {
    if (indice < 0 || indice >= cantidadPersonal) {
        return nullptr;
    }
    return personal[indice];
}

int Biblioteca::getCantidadPersonal() const {
    return cantidadPersonal;
}

Usuario* Biblioteca::buscarUsuario(int codigo) const {
    return usuarios.buscar(codigo);
}

Publicacion* Biblioteca::buscarLibro(int codigo) const {
    return libros.buscar(codigo);
}

Publicacion* Biblioteca::buscarLibro(const string& titulo) const {
    for (int i = 0; i < libros.getCantidad(); i++) {
        if (libros.obtener(i)->getTitulo() == titulo) {
            return libros.obtener(i);
        }
    }
    return nullptr;
}

void Biblioteca::registrarUsuario() {
    if (usuarios.estaLlena()) {
        cout << "No hay espacio para mas usuarios." << endl;
        return;
    }
    int codigo = leerEntero("Codigo del usuario: ", 1);
    if (buscarUsuario(codigo) != nullptr) {
        cout << "Error: ese codigo ya existe." << endl;
        return;
    }
    int tipo = leerEntero("Tipo (1 = Estudiante, 2 = Docente): ", 1, 2);
    string nombreUsuario = leerTexto("Nombre: ");
    Usuario* nuevo = nullptr;
    if (tipo == 1) {
        nuevo = new Estudiante(codigo, nombreUsuario, leerTexto("Carrera: "));
    } else {
        nuevo = new Docente(codigo, nombreUsuario, leerTexto("Departamento: "));
    }
    usuarios.agregar(nuevo);
    cout << "Usuario registrado." << endl;
}

void Biblioteca::registrarLibro() {
    if (libros.estaLlena()) {
        cout << "No hay espacio para mas libros." << endl;
        return;
    }
    DatosLibro datos;
    datos.codigo = leerEntero("Codigo del libro: ", 1);
    if (buscarLibro(datos.codigo) != nullptr) {
        cout << "Error: ese codigo ya existe." << endl;
        return;
    }
    int tipo = leerEntero("Tipo (1 = Libro de prestamo, 2 = Libro de referencia): ", 1, 2);
    datos.titulo = leerTexto("Titulo: ");
    datos.autor = leerTexto("Autor: ");
    datos.categoria = leerTexto("Categoria: ");
    Publicacion* nuevo = nullptr;
    if (tipo == 1) {
        nuevo = new Libro(datos);
    } else {
        nuevo = new LibroReferencia(datos);
    }
    libros.agregar(nuevo);
    cout << "Libro registrado." << endl;
}

void Biblioteca::mostrarUsuarios() const {
    if (usuarios.estaVacia()) {
        cout << "No hay usuarios registrados." << endl;
        return;
    }
    cout << "Codigo | Nombre | Tipo | Carrera o departamento | Dias de prestamo" << endl;
    for (int i = 0; i < usuarios.getCantidad(); i++) {
        usuarios.obtener(i)->mostrar();
    }
}

void Biblioteca::mostrarLibros() const {
    if (libros.estaVacia()) {
        cout << "No hay libros registrados." << endl;
        return;
    }
    cout << "Codigo | Titulo | Autor | Categoria | Tipo | Estado" << endl;
    for (int i = 0; i < libros.getCantidad(); i++) {
        libros.obtener(i)->mostrar();
        cout << endl;
    }
}

void Biblioteca::consultarLibro() const {
    int forma = leerEntero("Buscar por: 1 = Codigo (busqueda binaria), 2 = Titulo: ", 1, 2);
    Publicacion* encontrado = nullptr;
    if (forma == 1) {
        encontrado = buscarLibro(leerEntero("Codigo del libro a buscar: ", 1));
    } else {
        encontrado = buscarLibro(leerTexto("Titulo exacto: "));
    }
    if (encontrado == nullptr) {
        cout << "No se encontro el libro." << endl;
    } else {
        encontrado->mostrar();
        cout << endl;
    }
}

void Biblioteca::registrarPrestamo() {
    if (prestamos.estaLlena()) {
        cout << "No hay espacio para mas prestamos." << endl;
        return;
    }
    int codigo = leerEntero("Codigo del prestamo: ", 1);
    if (prestamos.buscar(codigo) != nullptr) {
        cout << "Error: ese codigo ya existe." << endl;
        return;
    }
    Usuario* usuario = buscarUsuario(leerEntero("Codigo del usuario: ", 1));
    if (usuario == nullptr) {
        cout << "Error: el usuario no existe." << endl;
        return;
    }
    Publicacion* libro = buscarLibro(leerEntero("Codigo del libro: ", 1));
    if (libro == nullptr) {
        cout << "Error: el libro no existe." << endl;
        return;
    }
    if (libro->getEstado() == "Prestado") {
        cout << "Error: el libro ya esta prestado." << endl;
        return;
    }
    if (libro->getTipo() == "Referencia") {
        cout << "Error: los libros de referencia solo se consultan en sala." << endl;
        return;
    }
    Fecha fecha = pedirFecha("Fecha de prestamo");
    Prestamo* nuevo = new Prestamo(codigo, usuario->getCodigo(), libro->getCodigo(), fecha, usuario->getDiasPrestamo());
    libro->prestar();
    prestamos.agregar(nuevo);
    cout << "Prestamo registrado. Fecha limite de devolucion: " << nuevo->getFechaLimite()
         << " (" << usuario->getTipo() << ": " << usuario->getDiasPrestamo() << " dias)." << endl;
}

void Biblioteca::registrarDevolucion() {
    Prestamo* prestamo = prestamos.buscar(leerEntero("Codigo del prestamo: ", 1));
    if (prestamo == nullptr) {
        cout << "Error: el prestamo no existe." << endl;
        return;
    }
    if (!prestamo->estaActivo()) {
        cout << "Error: ese prestamo ya fue devuelto." << endl;
        return;
    }
    int retraso = 0;
    bool registrada = false;
    while (!registrada) {
        try {
            retraso = prestamo->registrarDevolucion(pedirFecha("Fecha real de devolucion"));
            registrada = true;
        } catch (const invalid_argument& error) {
            cout << "Error: " << error.what() << endl;
        }
    }
    Publicacion* libro = buscarLibro(prestamo->getCodigoLibro());
    if (libro != nullptr) {
        libro->devolver();
    }
    cout << "Devolucion registrada.";
    if (retraso > 0) {
        cout << " Se devolvio con " << retraso << " dias de retraso.";
    }
    cout << endl;
}

void Biblioteca::mostrarPrestamos() const {
    if (prestamos.estaVacia()) {
        cout << "No hay prestamos registrados." << endl;
        return;
    }
    for (int i = 0; i < prestamos.getCantidad(); i++) {
        prestamos.obtener(i)->mostrar();
    }
}

void Biblioteca::mostrarReportes() const {
    Reporte::general(*this);
}

void Biblioteca::consultarCategoria() const {
    Reporte::librosPorCategoria(*this, leerTexto("Categoria a consultar: "));
}

void Biblioteca::mostrarEstadisticas() const {
    Resumen resumen = Reporte::calcularResumen(*this);
    cout << "--- ESTADISTICAS (miembros static) ---" << endl;
    cout << "Usuarios registrados: " << Usuario::getUsuariosRegistrados() << " de " << Coleccion<Usuario>::MAXIMO << endl;
    cout << "Libros registrados: " << Publicacion::getTotalPublicaciones() << " de " << Coleccion<Publicacion>::MAXIMO << endl;
    cout << "Libros disponibles: " << resumen.disponibles << " | Prestados: " << resumen.prestados
         << " | Solo en sala: " << resumen.soloSala << endl;
    cout << "Prestamos activos: " << Prestamo::getPrestamosActivos() << " | Devueltos: " << resumen.devueltos << endl;
    cout << "Personas creadas: " << Persona::getTotalPersonas() << " | Personal registrado: " << cantidadPersonal
         << " de " << MAX_PERSONAL << endl;
}
