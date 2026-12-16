#include "ListaClientes.h"

bool ListaClientes::anadir(const std::string& nombre, Conexion& conexion) {
    // TODO: requisito de concurrencia 4.
    return false;
}

void ListaClientes::quitar(const std::string& nombre) {
    // TODO
}

void ListaClientes::difundir(const std::string& linea, const std::string& excepto) {
    // TODO: requisito de concurrencia 6 ("Nunca dos mutex del reves").
}
