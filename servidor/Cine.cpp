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
    // Cogemos el unico mutex de Cine (RAII) para comprobar, marcar y guardar en un solo paso.
    std::lock_guard<std::mutex> lock(_mutex);

    // Buscamos la sala de la sesion pedida; si no existe (-1), devolvemos SinSesion.
    int indice = buscar(sesion);
    if (indice < 0) {
        return Resultado{false, Motivo::SinSesion, ""};
    }

    // Comprobamos que el numero de butacas este entre 1 y MAX_BUTACAS (4).
    if (butacas.empty() || butacas.size() > protocolo::MAX_BUTACAS) {
        return Resultado{false, Motivo::ButacaMal, ""};
    }

    // Primera pasada (todo o nada): comprobamos todas las butacas antes de ocupar ninguna.
    for (const std::string& b : butacas) {
        // Si la butaca esta mal escrita o fuera de A1..H10, fallamos con esa butaca.
        if (!_salas[indice].butacaValida(b)) {
            return Resultado{false, Motivo::ButacaMal, b};
        }
        // Si ya esta ocupada por alguien, fallamos con motivo Ocupada.
        if (!_salas[indice].estaLibre(b)) {
            return Resultado{false, Motivo::Ocupada, b};
        }
    }

    // Segunda pasada: como todas las butacas son validas y estan libres, ya las ocupamos.
    for (const std::string& b : butacas) {
        _salas[indice].ocupar(b, nombre);
    }

    // Guardamos en fichero mientras seguimos teniendo _mutex para que no haya escrituras mezcladas.
    guardar();

    // Todo ha ido bien: devolvemos correcto = true y sin motivo de error.
    return Resultado{true, Motivo::Ninguno, ""};
}

Resultado Cine::cancelar(const std::string& sesion, const std::vector<std::string>& butacas,
                         const std::string& nombre) {
    // Cogemos el unico mutex de Cine (RAII) para validar, liberar y guardar en un solo paso.
    std::lock_guard<std::mutex> lock(_mutex);

    // Buscamos la sala de la sesion pedida; si no existe (-1), devolvemos SinSesion.
    int indice = buscar(sesion);
    if (indice < 0) {
        return Resultado{false, Motivo::SinSesion, ""};
    }

    // Comprobamos que el numero de butacas este entre 1 y MAX_BUTACAS (4).
    if (butacas.empty() || butacas.size() > protocolo::MAX_BUTACAS) {
        return Resultado{false, Motivo::ButacaMal, ""};
    }

    // Primera pasada (todo o nada): comprobamos todas las butacas antes de liberar ninguna.
    for (const std::string& b : butacas) {
        // Si la butaca esta mal escrita o fuera de A1..H10, fallamos con esa butaca.
        if (!_salas[indice].butacaValida(b)) {
            return Resultado{false, Motivo::ButacaMal, b};
        }
        // Si no esta reservada a nombre de este usuario (o esta libre), fallamos con NoEsTuya.
        if (_salas[indice].titular(b) != nombre) {
            return Resultado{false, Motivo::NoEsTuya, b};
        }
    }

    // Segunda pasada: como todas las butacas son validas y son del usuario, ya las liberamos.
    for (const std::string& b : butacas) {
        _salas[indice].liberar(b);
    }

    // Guardamos en fichero mientras seguimos teniendo _mutex para que no haya escrituras mezcladas.
    guardar();

    // Todo ha ido bien: devolvemos correcto = true y sin motivo de error.
    return Resultado{true, Motivo::Ninguno, ""};
}
