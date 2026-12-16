#pragma once

#include <map>
#include <mutex>
#include <string>
#include <vector>

// Lo que comparten los dos hilos del cliente:
// - el hilo principal lee la sesion actual para enviar RESERVE y CANCEL;
// - el hilo receptor cambia la sesion actual y el mapa cuando llegan mensajes.
class EstadoCliente {
public:
    // Guarda la hora y el titulo de una sesion (al llegar las lineas SESSION).
    void guardarSesion(const std::string& sesion, const std::string& descripcion);

    // "Sesion S1 - 18:00 - Pelicula 1", o "Sesion S1" si no se conoce.
    std::string cabecera(const std::string& sesion);

    // La sesion que se esta viendo, o "" si todavia no se ha hecho ver.
    std::string sesionActual();

    // Al llegar MAP: la sesion pasa a ser la actual y se guarda su mapa.
    void ponerMapa(const std::string& sesion, const std::string& mapa);

    // Cambia esas butacas al simbolo indicado (protocolo::LIBRE, OCUPADA o MIA)
    // si la sesion es la actual. Devuelve true si ha cambiado algo (hay que redibujar).
    bool cambiarButacas(const std::string& sesion, const std::vector<std::string>& butacas,
                        const std::string& simbolo);

    // Copia del mapa de la sesion actual.
    std::string mapa();

private:
    std::mutex _mutex;
    std::string _sesion;                              // protegido por _mutex
    std::string _mapa;                                // protegido por _mutex
    std::map<std::string, std::string> _sesiones;     // protegido por _mutex
};
