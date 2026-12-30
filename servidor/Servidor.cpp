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
    // Si la linea viene vacia, no hay comando que tratar.
    if (partes.empty()) {
        return true;
    }

    const std::string& comando = partes[0];

    // RESERVE <sesion> <butaca1> [butaca2 ...]: reservamos en Cine y avisamos al resto con TAKEN.
    if (comando == protocolo::RESERVE && partes.size() >= 3) {
        std::string sesion = partes[1];
        std::vector<std::string> butacas = protocolo::resto(partes, 2);

        // Cine::reservar coge y suelta _mutex internamente antes de devolver el resultado.
        Resultado r = _cine.reservar(sesion, butacas, nombre);
        if (!r.correcto) {
            return conexion.enviar(textoError(r, sesion));
        }

        // Respondemos OK al cliente que ha hecho la reserva.
        std::string lista = protocolo::unir(butacas);
        if (!conexion.enviar(protocolo::unir({protocolo::OK, protocolo::RESERVE, sesion, lista}))) {
            return false;
        }

        // Difundimos TAKEN a los demas clientes ya con el mutex de Cine suelto.
        _clientes.difundir(protocolo::unir({protocolo::TAKEN, sesion, lista}), nombre);
        return true;
    }

    // CANCEL <sesion> <butaca1> [butaca2 ...]: cancelamos en Cine y avisamos al resto con FREED.
    if (comando == protocolo::CANCEL && partes.size() >= 3) {
        std::string sesion = partes[1];
        std::vector<std::string> butacas = protocolo::resto(partes, 2);

        // Cine::cancelar coge y suelta _mutex internamente antes de devolver el resultado.
        Resultado r = _cine.cancelar(sesion, butacas, nombre);
        if (!r.correcto) {
            return conexion.enviar(textoError(r, sesion));
        }

        // Respondemos OK al cliente que ha hecho la cancelacion.
        std::string lista = protocolo::unir(butacas);
        if (!conexion.enviar(protocolo::unir({protocolo::OK, protocolo::CANCEL, sesion, lista}))) {
            return false;
        }

        // Difundimos FREED a los demas clientes ya con el mutex de Cine suelto.
        _clientes.difundir(protocolo::unir({protocolo::FREED, sesion, lista}), nombre);
        return true;
    }

    // TODO: SESSIONS y MAP (tabla "Peticiones del cliente").
    return false;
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
