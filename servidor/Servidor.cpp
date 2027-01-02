#include "Servidor.h"

#include <exception>
#include <iostream>
#include <thread>

#include "Protocolo.h"

// Para leer una peticion:   std::vector<std::string> partes = protocolo::partir(linea);
//                           if (partes[0] == protocolo::RESERVE) ...
// Para montar un mensaje:   protocolo::unir({protocolo::OK, protocolo::RESERVE, sesion, ...})
// Las butacas de RESERVE S1 F5 F6:  protocolo::resto(partes, 2)  ->  {"F5", "F6"}

Servidor::Servidor(unsigned short puerto, Cine& cine)
    : _aceptador(_contexto), _cine(cine) {
    // TODO: open, bind y listen en el puerto (Tema 10).
}

void Servidor::ejecutar() {
    // TODO: bucle de accept() y un hilo por cliente (requisito de concurrencia 1).
}

void Servidor::mostrar(const std::string& texto) {
    // TODO: escribir en std::cout sin que se mezclen las lineas de varios hilos.
}

void Servidor::atender(asio::ip::tcp::socket socket) {
    // TODO: conversacion con un cliente, de HELLO a QUIT o a la desconexion.
    //       Requisito de concurrencia 7 ("Desconexiones").
}

bool Servidor::tratarPeticion(Conexion& conexion, const std::string& nombre,
                              const std::vector<std::string>& partes) {
    if (partes.empty()) {
        return conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}));
    }

    const std::string& tipo = partes[0];

    if (tipo == protocolo::SESSIONS) {
        if (partes.size() != 1) {
            return conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}));
        }
        std::vector<DatosSesion> lista = _cine.sesiones();
        for (const DatosSesion& s : lista) {
            std::string linea = protocolo::unir({protocolo::SESSION, s.id, s.hora, s.titulo});
            if (!conexion.enviar(linea)) {
                return false;
            }
        }
        return conexion.enviar(protocolo::END);
    }

    if (tipo == protocolo::MAP) {
        if (partes.size() != 2) {
            return conexion.enviar(protocolo::unir({protocolo::ERR, protocolo::BAD_COMMAND}));
        }
        const std::string& sesion = partes[1];
        std::string mapa;
        Resultado r = _cine.mapa(sesion, nombre, mapa);
        if (r.correcto) {
            return conexion.enviar(protocolo::unir({protocolo::MAP, sesion, mapa}));
        }
        return conexion.enviar(textoError(r, sesion));
    }

    // TODO: RESERVE y CANCEL (y avisos TAKEN / FREED).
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
