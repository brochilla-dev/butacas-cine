#include "PruebaCarrera.h"

#include <iostream>
#include <thread>

#include "Protocolo.h"

PruebaCarrera::PruebaCarrera(const std::string& servidor, unsigned short puerto, int hilos)
    : _servidor(servidor), _puerto(puerto), _hilos(hilos) {
}

void PruebaCarrera::mostrar(const std::string& texto) {
    std::lock_guard<std::mutex> lk(_mutex);
    std::cout << texto << std::endl;
}

bool PruebaCarrera::enviar(asio::ip::tcp::socket& socket, const std::string& texto) {
    std::string mensaje = texto + protocolo::FIN_LINEA;
    asio::error_code error;
    asio::write(socket, asio::buffer(mensaje), error);
    return !error;
}

bool PruebaCarrera::leerRespuesta(asio::ip::tcp::socket& socket, std::string& buffer,
                                  std::vector<std::string>& respuesta) {
    while (true) {
        asio::error_code error;
        std::size_t n = asio::read_until(socket, asio::dynamic_buffer(buffer, protocolo::MAX_LINEA),
                                         protocolo::FIN_LINEA, error);
        if (error) return false;
        std::vector<std::string> partes =
            protocolo::partir(buffer.substr(0, n - protocolo::FIN_LINEA.size()));
        buffer.erase(0, n);
        if (partes.empty()) continue;
        if (partes[0] == protocolo::WELCOME || partes[0] == protocolo::OK ||
            partes[0] == protocolo::ERR) {
            respuesta = partes;
            return true;
        }
        // Cualquier otra cosa (un aviso TAKEN o FREED de otro hilo) no es nuestra respuesta.
    }
}

void PruebaCarrera::intentar(int numero) {
    std::string nombre = "Prueba" + std::to_string(numero);
    asio::io_context contexto;
    asio::ip::tcp::socket socket(contexto);
    std::string buffer;
    std::vector<std::string> respuesta;
    asio::error_code error;

    // 1. Conectar y presentarse.
    asio::ip::tcp::resolver resolver(contexto);
    asio::connect(socket, resolver.resolve(_servidor, std::to_string(_puerto), error), error);
    bool bien = !error && enviar(socket, protocolo::unir({protocolo::HELLO, nombre})) &&
                leerRespuesta(socket, buffer, respuesta) && respuesta[0] == protocolo::WELCOME;

    // 2. Esperar a que todos esten listos (aunque este hilo haya fallado, para no bloquear a los demas).
    {
        std::unique_lock<std::mutex> lk(_mutex);
        _listos++;
        if (_listos == _hilos) {
            _salida = true;
            _todosListos.notify_all();
        }
        _todosListos.wait(lk, [this] { return _salida; });
    }

    // 3. Todos a la vez: la misma butaca.
    respuesta.clear();
    if (!bien) {
        mostrar(nombre + ": no ha podido conectarse o presentarse");
    } else if (!enviar(socket, protocolo::unir({protocolo::RESERVE, _sesion, _butaca})) ||
               !leerRespuesta(socket, buffer, respuesta)) {
        mostrar(nombre + ": se ha perdido la conexion");
        respuesta.clear();
    } else {
        mostrar(nombre + ": " + protocolo::unir(respuesta));
    }

    // 4. Contar la respuesta y esperar a que hayan respondido todos.
    //    Si quien la ha conseguido la cancelara antes, otro hilo mas lento
    //    podria encontrarla libre y conseguirla tambien: la prueba fallaria.
    bool ganador = !respuesta.empty() && respuesta[0] == protocolo::OK;
    bool ocupada = respuesta == std::vector<std::string>{protocolo::ERR, protocolo::TAKEN, _butaca};
    {
        std::unique_lock<std::mutex> lk(_mutex);
        if (ganador) _correctas++;
        if (ocupada) _ocupadas++;
        _respondidos++;
        if (_respondidos == _hilos) _todosListos.notify_all();
        _todosListos.wait(lk, [this] { return _respondidos == _hilos; });
    }

    // 5. Quien la ha conseguido, la cancela, para poder repetir la prueba.
    if (ganador && enviar(socket, protocolo::unir({protocolo::CANCEL, _sesion, _butaca}))) {
        leerRespuesta(socket, buffer, respuesta);
    }
    enviar(socket, protocolo::QUIT);
}

int PruebaCarrera::ejecutar() {
    std::vector<std::thread> hilos;
    for (int i = 1; i <= _hilos; ++i) {
        hilos.push_back(std::thread(&PruebaCarrera::intentar, this, i));
    }
    for (std::thread& h : hilos) h.join();

    std::string ocupada = protocolo::unir({protocolo::ERR, protocolo::TAKEN, _butaca});
    std::cout << "----------------------------------------" << std::endl;
    std::cout << protocolo::OK << ": " << _correctas << " (debe ser 1)" << std::endl;
    std::cout << ocupada << ": " << _ocupadas << " (debe ser " << _hilos - 1 << ")" << std::endl;
    if (_correctas == 1 && _ocupadas == _hilos - 1) {
        std::cout << "Resultado: CORRECTO" << std::endl;
    } else {
        std::cout << "Resultado: INCORRECTO" << std::endl;
    }
    return _correctas;
}
