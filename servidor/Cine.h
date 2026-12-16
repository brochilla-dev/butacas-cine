#pragma once

#include <mutex>
#include <string>
#include <vector>

#include "AlmacenFicheros.h"
#include "Sala.h"

// Por que no se ha podido hacer una operacion.
enum class Motivo {
    Ninguno,     // se ha hecho
    SinSesion,   // la sesion no existe
    ButacaMal,   // butaca mal escrita o fuera de la sala, o mas de 4 butacas
    Ocupada,     // al reservar: la butaca ya es de alguien
    NoEsTuya     // al cancelar: la butaca esta libre o es de otra persona
};

// Lo que devuelve Cine al terminar una operacion.
// Cine no escribe texto del protocolo: Servidor::textoError lo traduce a ERROR.
struct Resultado {
    bool correcto;        // true si la operacion se ha hecho
    Motivo motivo;        // si no es correcto, por que
    std::string butaca;   // la butaca que ha fallado (puede estar vacia)
};

// Todas las sesiones del cine. Aplica las reglas fijas del enunciado.
// Es un monitor: un unico mutex protege todas las salas y el fichero de reservas.
class Cine {
public:
    // Carga las sesiones y las reservas con el almacen.
    explicit Cine(AlmacenFicheros& almacen);

    // Copia de los datos de todas las sesiones, para responder a SESSIONS.
    std::vector<DatosSesion> sesiones();

    // Deja en "mapa" los 80 caracteres de la sesion vistos por "nombre".
    Resultado mapa(const std::string& sesion, const std::string& nombre, std::string& mapa);

    // Reserva entre 1 y 4 butacas. Todo o nada: si una falla, no se reserva ninguna.
    Resultado reservar(const std::string& sesion, const std::vector<std::string>& butacas,
                       const std::string& nombre);

    // Cancela butacas propias. Todo o nada: si una no es de "nombre", no se cancela ninguna.
    Resultado cancelar(const std::string& sesion, const std::vector<std::string>& butacas,
                       const std::string& nombre);

private:
    // Posicion de la sesion en _salas, o -1 si no existe. Llamar con _mutex cogido.
    int buscar(const std::string& sesion) const;
    // Guarda todas las reservas en el fichero. Llamar con _mutex cogido.
    void guardar();

    AlmacenFicheros& _almacen;
    std::mutex _mutex;
    std::vector<Sala> _salas;   // protegido por _mutex
};
