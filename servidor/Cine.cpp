#include "Cine.h"

#include "Protocolo.h"

Cine::Cine(AlmacenFicheros& almacen) : _almacen(almacen) {
    for (const DatosSesion& s : _almacen.cargarSesiones()) {
        _salas.emplace_back(s.id, s.hora, s.titulo);
    }
    for (const DatosReserva& r : _almacen.cargarReservas()) {
        int pos = buscar(r.sesion);
        if (pos != -1 && _salas[pos].butacaValida(r.butaca)) {
            _salas[pos].ocupar(r.butaca, r.nombre);
        }
    }
}

int Cine::buscar(const std::string& sesion) const {
    for (int i = 0; i < (int)_salas.size(); ++i) {
        if (_salas[i].id() == sesion) {
            return i;
        }
    }
    return -1;
}

void Cine::guardar() {
    // TODO: juntar las reservas de todas las salas (Sala::reservas) y pasarselas al almacen.
}

std::vector<DatosSesion> Cine::sesiones() {
    std::lock_guard<std::mutex> lock(_mutex);
    std::vector<DatosSesion> lista;
    lista.reserve(_salas.size());
    for (const Sala& sala : _salas) {
        lista.push_back(DatosSesion{sala.id(), sala.hora(), sala.titulo()});
    }
    return lista;
}

Resultado Cine::mapa(const std::string& sesion, const std::string& nombre, std::string& mapa) {
    std::lock_guard<std::mutex> lock(_mutex);
    int pos = buscar(sesion);
    if (pos == -1) {
        return Resultado{false, Motivo::SinSesion, ""};
    }
    mapa = _salas[pos].mapaPara(nombre);
    return Resultado{true, Motivo::Ninguno, ""};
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
