#include "AlmacenFicheros.h"

#include <fstream>
#include <sstream>

AlmacenFicheros::AlmacenFicheros(const std::filesystem::path& ficheroSesiones,
                                 const std::filesystem::path& ficheroReservas)
    : _ficheroSesiones(ficheroSesiones), _ficheroReservas(ficheroReservas) {
}

std::vector<DatosSesion> AlmacenFicheros::cargarSesiones() const {
    std::vector<DatosSesion> sesiones;
    std::ifstream fichero(_ficheroSesiones);
    std::string linea;
    while (std::getline(fichero, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();   // ficheros de Windows
        if (linea.empty()) continue;
        std::istringstream partes(linea);
        DatosSesion sesion;
        std::getline(partes, sesion.id, _separador[0]);
        std::getline(partes, sesion.hora, _separador[0]);
        std::getline(partes, sesion.titulo);
        if (!sesion.id.empty()) sesiones.push_back(sesion);
    }
    return sesiones;   // si el fichero no existe, el bucle no hace ninguna vuelta
}

std::vector<DatosReserva> AlmacenFicheros::cargarReservas() const {
    std::vector<DatosReserva> reservas;
    std::ifstream fichero(_ficheroReservas);
    std::string linea;
    while (std::getline(fichero, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (linea.empty()) continue;
        std::istringstream partes(linea);
        DatosReserva reserva;
        std::getline(partes, reserva.sesion, _separador[0]);
        std::getline(partes, reserva.butaca, _separador[0]);
        std::getline(partes, reserva.nombre);
        if (!reserva.nombre.empty()) reservas.push_back(reserva);
    }
    return reservas;
}

bool AlmacenFicheros::guardarReservas(const std::vector<DatosReserva>& reservas) const {
    std::ofstream fichero(_ficheroReservas);   // trunc: se reescribe entero
    if (!fichero) return false;
    for (const DatosReserva& r : reservas) {
        fichero << r.sesion << _separador << r.butaca << _separador << r.nombre << '\n';
    }
    return !fichero.fail();
}
