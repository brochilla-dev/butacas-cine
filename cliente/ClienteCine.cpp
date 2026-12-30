#include "ClienteCine.h"

#include <iostream>
#include <thread>

#include "Ordenes.h"
#include "Protocolo.h"

ClienteCine::ClienteCine(const std::string& servidor, unsigned short puerto)
    : _servidor(servidor), _puerto(puerto), _socket(_contexto) {
}

// ---- POR HACER -------------------------------------------------------------

bool ClienteCine::enviar(const std::string& texto) {
    // TODO: framing (anadir protocolo::FIN_LINEA). Solo envia el hilo principal.
    return false;
}

bool ClienteCine::leerLinea(std::string& linea) {
    // TODO: framing, como en el servidor, con _buffer (Tema 12).
    return false;
}

void ClienteCine::recibir() {
    // TODO: hilo receptor. Leer lineas hasta BYE o hasta que se cierre la conexion;
    //       cada linea se separa con protocolo::partir y se pasa a tratarMensaje.
    //       Si se cierra la conexion, avisar con _consola.
}

// ---- YA HECHO (salvo los dos TODO de ejecutar) -----------------------------

void ClienteCine::ejecutar() {
    // 1. Conectar.
    asio::error_code error;
    asio::ip::tcp::resolver resolver(_contexto);
    asio::ip::tcp::resolver::results_type destinos =
        resolver.resolve(_servidor, std::to_string(_puerto), error);
    if (!error) asio::connect(_socket, destinos, error);
    if (error) {
        _consola.escribir("No se puede conectar con " + _servidor + ":" + std::to_string(_puerto));
        return;
    }

    // 2. Pedir el nombre hasta que el servidor lo acepte.
    //    Todavia no hay hilo receptor: el hilo principal lee la respuesta.
    while (true) {
        _consola.escribir("Tu nombre (una palabra):");
        std::string nombre;
        if (!std::getline(std::cin, nombre)) return;
        std::vector<std::string> palabras = protocolo::partir(nombre);
        if (palabras.size() != 1) continue;
        std::string respuesta;
        if (!enviar(protocolo::unir({protocolo::HELLO, palabras[0]})) || !leerLinea(respuesta)) {
            _consola.escribir("Se ha perdido la conexion");
            return;
        }
        std::vector<std::string> partes = protocolo::partir(respuesta);
        if (!partes.empty() && partes[0] == protocolo::WELCOME) break;
        _consola.escribir(explicarError(partes));
    }

    // 3. Lanzar el hilo receptor y pedir la lista de sesiones.
    // TODO: lanzar aqui el hilo receptor, que ejecuta recibir().
    enviar(protocolo::SESSIONS);
    mostrarAyuda();

    // 4. Atender las ordenes hasta "salir".
    std::string linea;
    bool seguir = true;
    while (seguir && std::getline(std::cin, linea)) {
        std::vector<std::string> partes = protocolo::partir(linea);
        if (!partes.empty()) seguir = tratarOrden(partes);
    }
    if (seguir) enviar(protocolo::QUIT);   // fin de la entrada (Ctrl+Z / Ctrl+D) sin "salir"

    // TODO: esperar a que termine el hilo receptor (termina al recibir BYE
    //       o al cerrarse la conexion).
}

bool ClienteCine::tratarOrden(const std::vector<std::string>& partes) {
    // Las ordenes en minusculas; sesiones y butacas en mayusculas (f5 -> F5).
    std::string orden = protocolo::minusculas(partes[0]);
    std::vector<std::string> argumentos;
    for (const std::string& p : protocolo::resto(partes, 1)) {
        argumentos.push_back(protocolo::mayusculas(p));
    }

    bool enviado = true;
    if (orden == ordenes::SESIONES && argumentos.empty()) {
        enviado = enviar(protocolo::SESSIONS);
    } else if (orden == ordenes::VER && argumentos.size() == 1) {
        enviado = enviar(protocolo::unir({protocolo::MAP, argumentos[0]}));
    } else if (orden == ordenes::RESERVAR || orden == ordenes::CANCELAR) {
        // Comprobamos primero que el usuario haya elegido sesion antes de reservar o cancelar.
        std::string sesion = _estado.sesionActual();
        if (sesion.empty()) {
            _consola.escribir("Primero elige una sesion con " + ordenes::VER);
        } else if (argumentos.empty()) {
            _consola.escribir("Indica al menos una butaca, por ejemplo: " + orden + " F5");
        } else if (argumentos.size() > protocolo::MAX_BUTACAS) {
            // Limitamos en el cliente a MAX_BUTACAS (4) para avisar rapido sin esperar al servidor.
            _consola.escribir("Como mucho puedes indicar " + std::to_string(protocolo::MAX_BUTACAS) + " butacas");
        } else {
            // Traducimos la orden local ("reservar"/"cancelar") al comando del protocolo (RESERVE/CANCEL).
            std::string tipo = (orden == ordenes::RESERVAR) ? protocolo::RESERVE : protocolo::CANCEL;
            enviado = enviar(protocolo::unir({tipo, sesion, protocolo::unir(argumentos)}));
        }
    } else if (orden == ordenes::SALIR) {
        enviar(protocolo::QUIT);
        return false;
    } else {
        mostrarAyuda();
    }

    if (!enviado) {
        _consola.escribir("Se ha perdido la conexion con el servidor");
        return false;
    }
    return true;
}

void ClienteCine::dibujar() {
    std::string mapa = _estado.mapa();
    if (mapa.empty()) return;
    _consola.dibujarMapa(_estado.cabecera(_estado.sesionActual()), mapa,
                         protocolo::FILAS, protocolo::COLUMNAS);
}

void ClienteCine::tratarMensaje(const std::vector<std::string>& partes) {
    const std::string& tipo = partes[0];

    if (tipo == protocolo::SESSION && partes.size() >= 4) {
        // SESSION S1 18:00 Pelicula 1   (el titulo puede tener espacios)
        std::string titulo = protocolo::unir(protocolo::resto(partes, 3));
        _estado.guardarSesion(partes[1], partes[2] + " - " + titulo);
        _consola.escribir("  " + partes[1] + "  " + partes[2] + "  " + titulo);
    } else if (tipo == protocolo::END) {
        // fin de la lista de sesiones: nada que hacer
    } else if (tipo == protocolo::MAP && partes.size() == 3) {
        _estado.ponerMapa(partes[1], partes[2]);
        dibujar();
    } else if (tipo == protocolo::OK && partes.size() >= 4) {
        // OK RESERVE S1 F5 F6   /   OK CANCEL S1 F5
        std::vector<std::string> butacas = protocolo::resto(partes, 3);
        bool reserva = (partes[1] == protocolo::RESERVE);
        _consola.escribir((reserva ? "Reservadas: " : "Canceladas: ") + protocolo::unir(butacas));
        if (_estado.cambiarButacas(partes[2], butacas, reserva ? protocolo::MIA : protocolo::LIBRE)) {
            dibujar();
        }
    } else if ((tipo == protocolo::TAKEN || tipo == protocolo::FREED) && partes.size() >= 3) {
        // TAKEN S1 F5 F6   /   FREED S1 F5
        std::vector<std::string> butacas = protocolo::resto(partes, 2);
        std::string simbolo = (tipo == protocolo::TAKEN) ? protocolo::OCUPADA : protocolo::LIBRE;
        if (_estado.cambiarButacas(partes[1], butacas, simbolo)) dibujar();
    } else if (tipo == protocolo::ERR) {
        _consola.escribir(explicarError(partes));
    } else if (tipo == protocolo::BYE) {
        _consola.escribir("Hasta pronto");
    } else {
        _consola.escribir("Mensaje desconocido: " + protocolo::unir(partes));
    }
}

void ClienteCine::mostrarAyuda() {
    _consola.escribir("Ordenes: " + ordenes::SESIONES + " | " + ordenes::VER + " S1 | " +
                      ordenes::RESERVAR + " F5 F6 | " + ordenes::CANCELAR + " F5 | " +
                      ordenes::SALIR);
}

std::string ClienteCine::explicarError(const std::vector<std::string>& partes) {
    std::string codigo = partes.size() >= 2 ? partes[1] : "";
    std::string detalle = partes.size() >= 3 ? partes[2] : "";
    if (codigo == protocolo::TAKEN) {
        return "La butaca " + detalle + " ya esta ocupada. No se ha reservado ninguna.";
    }
    if (codigo == protocolo::NOT_YOURS) {
        return "La butaca " + detalle + " no es tuya. No se ha cancelado ninguna.";
    }
    if (codigo == protocolo::BAD_SEAT) {
        std::string reglas = "de A1 a H10, como mucho " + std::to_string(protocolo::MAX_BUTACAS);
        if (detalle.empty()) return "Butacas incorrectas (" + reglas + ").";
        return "Butaca incorrecta " + detalle + " (" + reglas + ").";
    }
    if (codigo == protocolo::NO_SESSION) return "No existe la sesion " + detalle;
    if (codigo == protocolo::NAME_TAKEN) return "Ese nombre ya esta en uso. Elige otro.";
    if (codigo == protocolo::NO_NAME) return "Todavia no te has presentado con un nombre.";
    if (codigo == protocolo::BAD_COMMAND) return "El servidor no ha entendido el mensaje.";
    return "Error del servidor: " + protocolo::unir(partes);
}
