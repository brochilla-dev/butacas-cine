#include "EstadoCliente.h"

#include "Protocolo.h"

void EstadoCliente::guardarSesion(const std::string& sesion, const std::string& descripcion) {
    std::lock_guard<std::mutex> lk(_mutex);
    _sesiones[sesion] = descripcion;
}

std::string EstadoCliente::cabecera(const std::string& sesion) {
    std::lock_guard<std::mutex> lk(_mutex);
    auto it = _sesiones.find(sesion);
    if (it != _sesiones.end()) {
        return "Sesion " + sesion + " - " + it->second;
    }
    return "Sesion " + sesion;
}

std::string EstadoCliente::sesionActual() {
    std::lock_guard<std::mutex> lk(_mutex);
    return _sesion;
}

void EstadoCliente::ponerMapa(const std::string& sesion, const std::string& mapa) {
    std::lock_guard<std::mutex> lk(_mutex);
    _sesion = sesion;
    _mapa = mapa;
}

bool EstadoCliente::cambiarButacas(const std::string& sesion,
                                   const std::vector<std::string>& butacas,
                                   const std::string& simbolo) {
    std::lock_guard<std::mutex> lk(_mutex);
    if (_sesion != sesion || _mapa.empty() || simbolo.empty()) {
        return false;
    }
    bool cambiado = false;
    for (const std::string& b : butacas) {
        int idx = protocolo::indiceButaca(b);
        if (idx >= 0 && idx < (int)_mapa.size()) {
            _mapa[idx] = simbolo[0];
            cambiado = true;
        }
    }
    return cambiado;
}

std::string EstadoCliente::mapa() {
    std::lock_guard<std::mutex> lk(_mutex);
    return _mapa;
}
