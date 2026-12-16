#pragma once

#include <map>
#include <mutex>
#include <string>

#include "Conexion.h"

// Los clientes conectados, por nombre. La usan todos los hilos de cliente.
class ListaClientes {
public:
    // Si el nombre esta libre, anade el cliente y devuelve true.
    // Si ya hay alguien con ese nombre, no hace nada y devuelve false.
    // Comprobar y anadir se hace con el mutex cogido: es UN solo paso.
    bool anadir(const std::string& nombre, Conexion& conexion);

    // Quita el cliente. Hay que llamarlo antes de que se destruya su Conexion.
    void quitar(const std::string& nombre);

    // Envia la linea a todos los clientes menos a "excepto".
    void difundir(const std::string& linea, const std::string& excepto);

private:
    std::mutex _mutex;
    // La Conexion vive en el hilo de su cliente (variable local de Servidor::atender).
    // Aqui solo se guarda su direccion, y se quita antes de que se destruya.
    std::map<std::string, Conexion*> _clientes;   // protegido por _mutex
};
