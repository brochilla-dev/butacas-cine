#pragma once

#include <condition_variable>
#include <mutex>
#include <string>
#include <vector>

#include <asio.hpp>

// Lanza N hilos. Cada uno abre su conexion, hace HELLO PruebaN, espera a que
// todos esten listos y entonces pide RESERVE S1 A1, todos a la vez.
// Con el servidor correcto, exactamente uno recibe OK.
// Al final, quien la ha conseguido la cancela, para poder repetir la prueba.
class PruebaCarrera {
public:
    PruebaCarrera(const std::string& servidor, unsigned short puerto, int hilos);

    // Ejecuta la prueba y escribe el resultado. Devuelve el numero de OK.
    int ejecutar();

private:
    // Lo que hace cada hilo. "numero" va de 1 a N.
    void intentar(int numero);

    // Envia el texto y el fin de linea por ese socket.
    bool enviar(asio::ip::tcp::socket& socket, const std::string& texto);

    // Lee lineas hasta encontrar una respuesta (WELCOME, OK o ERROR) y la deja
    // separada en "respuesta" (protocolo::partir). Los avisos TAKEN o FREED que
    // lleguen antes se saltan: no son la respuesta a nuestra peticion.
    bool leerRespuesta(asio::ip::tcp::socket& socket, std::string& buffer,
                       std::vector<std::string>& respuesta);

    // Escribe una linea en la consola (la usan todos los hilos).
    void mostrar(const std::string& texto);

    std::string _sesion = "S1";         // la sesion y la butaca que piden todos
    std::string _butaca = "A1";
    std::string _servidor;
    unsigned short _puerto;
    int _hilos;

    std::mutex _mutex;                  // protege todo lo de abajo y std::cout
    std::condition_variable _todosListos;
    int _listos = 0;                    // hilos que ya han hecho HELLO
    bool _salida = false;               // true cuando todos estan listos
    int _correctas = 0;                 // respuestas OK
    int _ocupadas = 0;                  // respuestas ERROR TAKEN A1
    int _respondidos = 0;               // hilos que ya tienen su respuesta (o han fallado)
};
