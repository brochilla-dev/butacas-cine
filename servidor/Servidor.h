#pragma once

#include <mutex>
#include <string>
#include <vector>

#include <asio.hpp>

#include "Cine.h"
#include "Conexion.h"
#include "ListaClientes.h"

// Servidor TCP con un hilo por cliente (Tema 11).
// atender() es la parte del protocolo: lee lineas, comprueba su formato
// y traduce entre el protocolo y Cine.
class Servidor {
public:
    Servidor(unsigned short puerto, Cine& cine);

    // Bucle de accept(): no termina nunca.
    void ejecutar();

private:
    // Lo ejecuta el hilo de cada cliente, de principio a fin.
    void atender(asio::ip::tcp::socket socket);

    // Trata una peticion de un cliente que ya ha hecho HELLO.
    // "partes" es la linea ya separada con protocolo::partir.
    // Devuelve false si ya no se le puede escribir al cliente.
    bool tratarPeticion(Conexion& conexion, const std::string& nombre,
                        const std::vector<std::string>& partes);

    // Convierte un Resultado con error en "ERROR <codigo> [detalle]" (YA HECHO).
    std::string textoError(const Resultado& r, const std::string& sesion);

    // Escribe una linea en la consola del servidor (la usan todos los hilos).
    void mostrar(const std::string& texto);

    asio::io_context _contexto;
    asio::ip::tcp::acceptor _aceptador;
    Cine& _cine;
    ListaClientes _clientes;
    std::mutex _mutexConsola;   // protege std::cout
};
