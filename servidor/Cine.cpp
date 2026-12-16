#include "Cine.h"

#include "Protocolo.h"

Cine::Cine(AlmacenFicheros& almacen) : _almacen(almacen) {
    for (const DatosSesion& s : _almacen.cargarSesiones()) {
        _salas.emplace_back(s.id, s.hora, s.titulo);
    }
    for (const DatosReserva& r : _almacen.cargarReservas()) {
        int idx = buscar(r.sesion);
        if (idx != -1 && _salas[idx].butacaValida(r.butaca)) {
            _salas[idx].ocupar(r.butaca, r.nombre);
        }
    }
}

int Cine::buscar(const std::string& sesion) const {
    for (std::size_t i = 0; i < _salas.size(); ++i) {
        if (_salas[i].id() == sesion) return (int)i;
    }
    return -1;
}

void Cine::guardar() {
    std::vector<DatosReserva> todas;
    for (const Sala& s : _salas) {
        std::vector<DatosReserva> deSala = s.reservas();
        todas.insert(todas.end(), deSala.begin(), deSala.end());
    }
    _almacen.guardarReservas(todas);
}

std::vector<DatosSesion> Cine::sesiones() {
    std::lock_guard<std::mutex> lk(_mutex);
    std::vector<DatosSesion> lista;
    for (const Sala& s : _salas) {
        lista.push_back(DatosSesion{s.id(), s.hora(), s.titulo()});
    }
    return lista;
}

Resultado Cine::mapa(const std::string& sesion, const std::string& nombre, std::string& mapa) {
    std::lock_guard<std::mutex> lk(_mutex);
    int idx = buscar(sesion);
    if (idx == -1) return Resultado{false, Motivo::SinSesion, ""};
    mapa = _salas[idx].mapaPara(nombre);
    return Resultado{true, Motivo::Ninguno, ""};
}

Resultado Cine::reservar(const std::string& sesion, const std::vector<std::string>& butacas,
                         const std::string& nombre) {
    std::lock_guard<std::mutex> lk(_mutex);
    int idx = buscar(sesion);
    if (idx == -1) return Resultado{false, Motivo::SinSesion, ""};

    if (butacas.empty() || butacas.size() > protocolo::MAX_BUTACAS) {
        std::string detalle = butacas.size() > protocolo::MAX_BUTACAS
                                  ? butacas[protocolo::MAX_BUTACAS]
                                  : "";
        return Resultado{false, Motivo::ButacaMal, detalle};
    }

    for (std::size_t i = 0; i < butacas.size(); ++i) {
        const std::string& b = butacas[i];
        if (!_salas[idx].butacaValida(b)) {
            return Resultado{false, Motivo::ButacaMal, b};
        }
        if (!_salas[idx].estaLibre(b)) {
            return Resultado{false, Motivo::Ocupada, b};
        }
        for (std::size_t j = 0; j < i; ++j) {
            if (butacas[j] == b) {
                return Resultado{false, Motivo::Ocupada, b};
            }
        }
    }

    for (const std::string& b : butacas) {
        _salas[idx].ocupar(b, nombre);
    }
    guardar();
    return Resultado{true, Motivo::Ninguno, ""};
}

Resultado Cine::cancelar(const std::string& sesion, const std::vector<std::string>& butacas,
                         const std::string& nombre) {
    std::lock_guard<std::mutex> lk(_mutex);
    int idx = buscar(sesion);
    if (idx == -1) return Resultado{false, Motivo::SinSesion, ""};

    if (butacas.empty() || butacas.size() > protocolo::MAX_BUTACAS) {
        std::string detalle = butacas.size() > protocolo::MAX_BUTACAS
                                  ? butacas[protocolo::MAX_BUTACAS]
                                  : "";
        return Resultado{false, Motivo::ButacaMal, detalle};
    }

    for (std::size_t i = 0; i < butacas.size(); ++i) {
        const std::string& b = butacas[i];
        if (!_salas[idx].butacaValida(b)) {
            return Resultado{false, Motivo::ButacaMal, b};
        }
        if (_salas[idx].titular(b) != nombre) {
            return Resultado{false, Motivo::NoEsTuya, b};
        }
        for (std::size_t j = 0; j < i; ++j) {
            if (butacas[j] == b) {
                return Resultado{false, Motivo::NoEsTuya, b};
            }
        }
    }

    for (const std::string& b : butacas) {
        _salas[idx].liberar(b);
    }
    guardar();
    return Resultado{true, Motivo::Ninguno, ""};
}

std::vector<DatosSesion> Cine::sesiones() {
    // TODO
    return std::vector<DatosSesion>();
}

Resultado Cine::mapa(const std::string& sesion, const std::string& nombre, std::string& mapa) {
    // TODO
    return Resultado{false, Motivo::SinSesion, ""};
}

Resultado Cine::reservar(const std::string& sesion, const std::vector<std::string>& butacas,
                         const std::string& nombre) {
    // TODO: reglas fijas del enunciado (como mucho protocolo::MAX_BUTACAS) y
    //       requisito de concurrencia 2 ("Comprobar y reservar en un solo paso").
    return Resultado{false, Motivo::SinSesion, ""};
}

Resultado Cine::cancelar(const std::string& sesion, const std::vector<std::string>& butacas,
                         const std::string& nombre) {
    // TODO: solo se cancelan butacas de "nombre"; todo o nada.
    return Resultado{false, Motivo::SinSesion, ""};
}
