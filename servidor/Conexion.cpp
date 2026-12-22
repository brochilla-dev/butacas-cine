#include "Conexion.h"

#include "Protocolo.h"

Conexion::Conexion(asio::ip::tcp::socket socket) : _socket(std::move(socket)) {
}

bool Conexion::leerLinea(std::string& linea, bool& demasiadoLarga) {
    // TODO: framing. Requisito de concurrencia 8 ("Lectura de lineas como en el Tema 12"),
    //       con protocolo::FIN_LINEA y protocolo::MAX_LINEA.
    demasiadoLarga = false;
    asio::error_code error;
    std::size_t n = asio::read_until( // almacena en n el tamaño de bytes.
        _socket, // de donde lee los bytes, conexión TCP.
        asio::dynamic_buffer(_buffer,protocolo::MAX_LINEA), // va metiendo bytes al buffer hasta un tope.
        protocolo::FIN_LINEA, // aqui es donde tiene que parar.
        error // mensaje de error
        );

    if (error == asio::error::not_found){ // aqui comprobamos si es demasiado largo lo que envia el cliente.
        demasiadoLarga = true;
        return false;
    }else if(error){ // si da error directamente return false.
        return false;
    }
    linea = _buffer.substr(0,n-1);
    _buffer.erase(0,n);
    return true;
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
