#include "EstadoCliente.h"

#include "Protocolo.h"

void EstadoCliente::guardarSesion(const std::string& sesion, const std::string& descripcion) {
    // TODO
}

std::string EstadoCliente::cabecera(const std::string& sesion) {
    // TODO
    return "Sesion " + sesion;
}

std::string EstadoCliente::sesionActual() {
    // TODO
    return "";
}

void EstadoCliente::ponerMapa(const std::string& sesion, const std::string& mapa) {
    // TODO
}

bool EstadoCliente::cambiarButacas(const std::string& sesion,
                                   const std::vector<std::string>& butacas,
                                   const std::string& simbolo) {
    // TODO: la posicion de cada butaca en _mapa es protocolo::indiceButaca(butaca).
    return false;
}

std::string EstadoCliente::mapa() {
    // TODO
    return "";
}
