#include "Cine.h"

#include "Protocolo.h"

Cine::Cine(AlmacenFicheros& almacen) : _almacen(almacen) {
    // TODO: crear una Sala por cada sesion de _almacen.cargarSesiones()
    //       y ocupar las butacas de _almacen.cargarReservas().
}

int Cine::buscar(const std::string& sesion) const {
    // TODO
    return -1;
}

void Cine::guardar() {
    // TODO: juntar las reservas de todas las salas (Sala::reservas) y pasarselas al almacen.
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
