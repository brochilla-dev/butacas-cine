#pragma once

#include <filesystem>
#include <string>
#include <vector>

// Una sesion tal como esta escrita en sesiones.txt: S1|18:00|Pelicula 1
struct DatosSesion {
    std::string id;
    std::string hora;
    std::string titulo;
};

// Una butaca reservada tal como esta escrita en reservas.txt: S1|F5|Nombre1
struct DatosReserva {
    std::string sesion;
    std::string butaca;
    std::string nombre;
};

// Capa de datos. Es la unica clase que lee y escribe los ficheros.
// No conoce ninguna regla del cine: solo guarda y recupera lineas.
class AlmacenFicheros {
public:
    // Rutas completas de los dos ficheros (normalmente, la carpeta que da BuscadorDatos).
    AlmacenFicheros(const std::filesystem::path& ficheroSesiones,
                    const std::filesystem::path& ficheroReservas);

    // Lee sesiones.txt. Si el fichero no existe, devuelve una lista vacia.
    std::vector<DatosSesion> cargarSesiones() const;

    // Lee reservas.txt. Si el fichero no existe, devuelve una lista vacia.
    std::vector<DatosReserva> cargarReservas() const;

    // Reescribe reservas.txt entero con estas reservas.
    // Devuelve false si no se ha podido escribir.
    bool guardarReservas(const std::vector<DatosReserva>& reservas) const;

private:
    std::filesystem::path _ficheroSesiones;
    std::filesystem::path _ficheroReservas;
    std::string _separador = "|";   // entre los campos de cada linea
};
