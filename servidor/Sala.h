#pragma once

#include <string>
#include <vector>

#include "AlmacenFicheros.h"

// Las butacas de UNA sesion y a nombre de quien esta cada una.
// No tiene mutex: solo se usa desde Cine, con el mutex de Cine cogido.
// Las butacas se escriben como en el protocolo: "A1" ... "H10".
class Sala {
public:
    Sala(const std::string& id, const std::string& hora, const std::string& titulo);

    std::string id() const;
    std::string hora() const;
    std::string titulo() const;

    // true si la butaca esta bien escrita y existe en la sala.
    bool butacaValida(const std::string& butaca) const;

    // Las cuatro siguientes solo se llaman con butacas validas.
    bool estaLibre(const std::string& butaca) const;
    std::string titular(const std::string& butaca) const;   // "" si esta libre
    void ocupar(const std::string& butaca, const std::string& nombre);
    void liberar(const std::string& butaca);

    // Los 80 caracteres del mapa vistos por "nombre" (YA HECHO):
    // LIBRE, OCUPADA (de otra persona) o MIA. Orden A1, A2 ... A10, B1 ... H10.
    std::string mapaPara(const std::string& nombre) const;

    // Las butacas ocupadas de esta sala, para guardarlas en el fichero (YA HECHO).
    std::vector<DatosReserva> reservas() const;

private:
    std::string _id;
    std::string _hora;
    std::string _titulo;
    std::vector<std::string> _titulares;   // una por butaca (protocolo::indiceButaca); "" = libre
};
