#include "Conexion.h"

#include "Protocolo.h"

Conexion::Conexion(asio::ip::tcp::socket socket) : _socket(std::move(socket)) {
}

bool Conexion::leerLinea(std::string& linea, bool& demasiadoLarga) {
    // TODO: framing. Requisito de concurrencia 8 ("Lectura de lineas como en el Tema 12"),
    //       con protocolo::FIN_LINEA y protocolo::MAX_LINEA.
    demasiadoLarga = false;
    return false;
}

bool Conexion::enviar(const std::string& texto) {
    // TODO: framing (anadir protocolo::FIN_LINEA) y requisito de concurrencia 5
    //       ("Escritura en un socket protegida").
    return false;
}

std::string Conexion::descripcion() {
    // TODO: "ip:puerto" del otro extremo, sin excepciones (con asio::error_code).
    return "desconocido";
}
