#pragma once

#include <mutex>
#include <string>

#include <asio.hpp>

// El socket de UN cliente.
// - Solo lee el hilo de ese cliente (leerLinea).
// - Escriben dos hilos: el suyo (respuestas) y otros (avisos de ListaClientes::difundir).
//   Por eso todo envio pasa por enviar(), que coge _mutexEnvio.
class Conexion {
public:
    explicit Conexion(asio::ip::tcp::socket socket);

    // Lee la siguiente linea, sin el fin de linea. Devuelve false si el cliente se ha
    // desconectado o ha habido un error. Si la linea supera protocolo::MAX_LINEA
    // caracteres, devuelve false y pone demasiadoLarga a true.
    bool leerLinea(std::string& linea, bool& demasiadoLarga);

    // Envia el texto y el fin de linea, todo de una vez.
    // Devuelve false si no se ha podido enviar.
    bool enviar(const std::string& texto);

    // "ip:puerto" del cliente, para los mensajes del servidor.
    std::string descripcion();

private:
    asio::ip::tcp::socket _socket;
    std::string _buffer;        // lo leido que aun no se ha procesado (Tema 12)
    std::mutex _mutexEnvio;     // protege las escrituras en _socket
};
