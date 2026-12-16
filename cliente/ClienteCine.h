#pragma once

#include <string>
#include <vector>

#include <asio.hpp>

#include "Consola.h"
#include "EstadoCliente.h"

// Cliente de consola con dos hilos:
// - el hilo principal (ejecutar) lee las ordenes del teclado y envia los mensajes;
// - el hilo receptor (recibir) muestra todo lo que llega del servidor.
class ClienteCine {
public:
    ClienteCine(const std::string& servidor, unsigned short puerto);

    // Conecta, pide el nombre, lanza el hilo receptor y atiende las ordenes
    // hasta "salir". Devuelve cuando el cliente ha terminado.
    void ejecutar();

private:
    // Hilo receptor: lee lineas del servidor hasta BYE o desconexion.
    void recibir();

    // Lo que hace el hilo receptor con cada linea que llega
    // ("partes" es la linea ya separada con protocolo::partir).
    void tratarMensaje(const std::vector<std::string>& partes);

    // Traduce una orden en espanol a un mensaje del protocolo y lo envia.
    // Devuelve false si el usuario ha escrito "salir" o la conexion se ha perdido.
    bool tratarOrden(const std::vector<std::string>& partes);

    // Convierte "ERROR <codigo> [detalle]" en un texto para la persona usuaria (YA HECHO).
    std::string explicarError(const std::vector<std::string>& partes);

    // Envia el texto y el fin de linea. Solo envia el hilo principal.
    bool enviar(const std::string& texto);

    // Lee la siguiente linea del servidor, sin el fin de linea. false si se ha cerrado.
    bool leerLinea(std::string& linea);

    // Dibuja el mapa de la sesion actual.
    void dibujar();

    // Texto de ayuda con las ordenes.
    void mostrarAyuda();

    std::string _servidor;
    unsigned short _puerto;
    asio::io_context _contexto;
    asio::ip::tcp::socket _socket;
    std::string _buffer;   // lo leido del servidor que aun no se ha procesado
    Consola _consola;
    EstadoCliente _estado;
};
