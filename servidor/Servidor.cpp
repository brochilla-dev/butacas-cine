#include "Servidor.h"

#include <exception>
#include <iostream>
#include <thread>

#include "Protocolo.h"

Servidor::Servidor(unsigned short puerto, Cine& cine)
    : _aceptador(_contexto), _cine(cine) {
    asio::ip::tcp::endpoint punto(asio::ip::tcp::v4(), puerto);
    _aceptador.open(punto.protocol());
    _aceptador.set_option(asio::socket_base::reuse_address(true));
    _aceptador.bind(punto);
    _aceptador.listen();
}

void Servidor::ejecutar() {
    while (true) {
        asio::error_code error;
        asio::ip::tcp::socket socket(_contexto);
        _aceptador.accept(socket, error);
        if (error) continue;
        std::thread(&Servidor::atender, this, std::move(socket)).detach();
    }
}

void Servidor::mostrar(const std::string& texto) {
    std::lock_guard<std::mutex> lk(_mutexConsola);
    std::cout << texto << std::endl;
}

void Servidor::atender(asio::ip::tcp::socket socket) {
    Conexion conexion(std::move(socket));
    std::string desc = conexion.descripcion();
    mostrar("Cliente conectado desde " + desc);

    std::string nombre;

    // 1. Fase de presentacion: esperar HELLO nombre valido
    while (nombre.empty()) {
        std::string linea;
        bool demasiadoLarga = false;
        if (!conexion.leerLinea(linea, demasiadoLarga)) {
            if (demasiadoLarga) {
                conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}));
            }
            mostrar("Cliente desconectado (" + desc + ")");
            return;
        }

        std::vector<std::string> partes = protocolo::partir(linea);
        if (partes.empty()) {
            if (!conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}))) break;
            continue;
        }

        const std::string& cmd = partes[0];
        if (cmd == protocolo::QUIT && partes.size() == 1) {
            conexion.enviar(protocolo::BYE);
            mostrar("Cliente desconectado (" + desc + ")");
            return;
        }

        if (cmd == protocolo::HELLO) {
            if (partes.size() != 2) {
                if (!conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}))) break;
                continue;
            }
            if (!_clientes.anadir(partes[1], conexion)) {
                if (!conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::NAME_TAKEN, partes[1]}))) break;
                continue;
            }
            nombre = partes[1];
            if (!conexion.enviar(protocolo::unir({protocolo::WELCOME, nombre}))) {
                _clientes.quitar(nombre);
                mostrar("Cliente desconectado (" + desc + ")");
                return;
            }
            mostrar("Identificado: " + nombre + " (" + desc + ")");
        } else if (cmd == protocolo::SESSIONS || cmd == protocolo::MAP ||
                   cmd == protocolo::RESERVE || cmd == protocolo::CANCEL) {
            if (!conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::NO_NAME}))) break;
        } else {
            if (!conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}))) break;
        }
    }

    // 2. Fase de peticiones normales hasta QUIT o desconexion
    while (!nombre.empty()) {
        std::string linea;
        bool demasiadoLarga = false;
        if (!conexion.leerLinea(linea, demasiadoLarga)) {
            if (demasiadoLarga) {
                conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}));
            }
            break;
        }

        std::vector<std::string> partes = protocolo::partir(linea);
        if (partes.empty()) {
            if (!conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}))) break;
            continue;
        }

        if (partes[0] == protocolo::QUIT) {
            if (partes.size() == 1) {
                conexion.enviar(protocolo::BYE);
                break;
            }
            if (!conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}))) break;
            continue;
        }

        if (!tratarPeticion(conexion, nombre, partes)) {
            break;
        }
    }

    if (!nombre.empty()) {
        _clientes.quitar(nombre);
        mostrar("Desconectado: " + nombre + " (" + desc + ")");
    }
}

bool Servidor::tratarPeticion(Conexion& conexion, const std::string& nombre,
                              const std::vector<std::string>& partes) {
    const std::string& cmd = partes[0];

    if (cmd == protocolo::SESSIONS) {
        if (partes.size() != 1) {
            return conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}));
        }
        for (const DatosSesion& s : _cine.sesiones()) {
            if (!conexion.enviar(protocolo::unir({protocolo::SESSION, s.id, s.hora, s.titulo}))) {
                return false;
            }
        }
        return conexion.enviar(protocolo::END);
    }

    if (cmd == protocolo::MAP) {
        if (partes.size() != 2) {
            return conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}));
        }
        std::string mapa;
        Resultado r = _cine.mapa(partes[1], nombre, mapa);
        if (!r.correcto) {
            return conexion.enviar(textoError(r, partes[1]));
        }
        return conexion.enviar(protocolo::unir({protocolo::MAP, partes[1], mapa}));
    }

    if (cmd == protocolo::RESERVE) {
        if (partes.size() < 3) {
            return conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}));
        }
        std::vector<std::string> butacas = protocolo::resto(partes, 2);
        Resultado r = _cine.reservar(partes[1], butacas, nombre);
        if (!r.correcto) {
            return conexion.enviar(textoError(r, partes[1]));
        }
        bool ok = conexion.enviar(
            protocolo::unir({protocolo::OK, protocolo::RESERVE, partes[1], protocolo::unir(butacas)}));
        _clientes.difundir(
            protocolo::unir({protocolo::TAKEN, partes[1], protocolo::unir(butacas)}), nombre);
        return ok;
    }

    if (cmd == protocolo::CANCEL) {
        if (partes.size() < 3) {
            return conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}));
        }
        std::vector<std::string> butacas = protocolo::resto(partes, 2);
        Resultado r = _cine.cancelar(partes[1], butacas, nombre);
        if (!r.correcto) {
            return conexion.enviar(textoError(r, partes[1]));
        }
        bool ok = conexion.enviar(
            protocolo::unir({protocolo::OK, protocolo::CANCEL, partes[1], protocolo::unir(butacas)}));
        _clientes.difundir(
            protocolo::unir({protocolo::FREED, partes[1], protocolo::unir(butacas)}), nombre);
        return ok;
    }

    return conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}));
}

// ---- YA HECHO -------------------------------------------------------------

std::string Servidor::textoError(const Resultado& r, const std::string& sesion) {
    std::vector<std::string> partes = {protocolo::ERR};
    switch (r.motivo) {
        case Motivo::SinSesion: partes.push_back(protocolo::NO_SESSION); partes.push_back(sesion); break;
        case Motivo::Ocupada:   partes.push_back(protocolo::TAKEN); break;
        case Motivo::NoEsTuya:  partes.push_back(protocolo::NOT_YOURS); break;
        default:                partes.push_back(protocolo::BAD_SEAT); break;
    }
    if (r.motivo != Motivo::SinSesion && !r.butaca.empty()) partes.push_back(r.butaca);
    return protocolo::unir(partes);
}
