#include "ListaClientes.h"

bool ListaClientes::anadir(const std::string& nombre, Conexion& conexion) {
    std::lock_guard<std::mutex> lk(_mutex);
    if (_clientes.find(nombre) != _clientes.end()) {
        return false;
    }
    _clientes[nombre] = &conexion;
    return true;
}

void ListaClientes::quitar(const std::string& nombre) {
    std::lock_guard<std::mutex> lk(_mutex);
    _clientes.erase(nombre);
}

void ListaClientes::difundir(const std::string& linea, const std::string& excepto) {
    std::lock_guard<std::mutex> lk(_mutex);
    for (auto& par : _clientes) {
        if (par.first != excepto) {
            par.second->enviar(linea);
        }
    }
}
