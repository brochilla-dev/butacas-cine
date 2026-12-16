#include "Conexion.h"

#include "Protocolo.h"

Conexion::Conexion(asio::ip::tcp::socket socket) : _socket(std::move(socket)) {
}

bool Conexion::leerLinea(std::string& linea, bool& demasiadoLarga) {
    demasiadoLarga = false;
    asio::error_code error;
    std::size_t n = asio::read_until(_socket,
                                     asio::dynamic_buffer(_buffer, protocolo::MAX_LINEA),
                                     protocolo::FIN_LINEA, error);
    if (error == asio::error::not_found) {
        demasiadoLarga = true;
        return false;
    }
    if (error) {
        return false;
    }
    linea = _buffer.substr(0, n - protocolo::FIN_LINEA.size());
    _buffer.erase(0, n);
    return true;
}

bool Conexion::enviar(const std::string& texto) {
    std::lock_guard<std::mutex> lk(_mutexEnvio);
    std::string mensaje = texto + protocolo::FIN_LINEA;
    asio::error_code error;
    asio::write(_socket, asio::buffer(mensaje), error);
    return !error;
}

std::string Conexion::descripcion() {
    asio::error_code error;
    asio::ip::tcp::endpoint remoto = _socket.remote_endpoint(error);
    if (error) return "desconocido";
    return remoto.address().to_string() + ":" + std::to_string(remoto.port());
}
