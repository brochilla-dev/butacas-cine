#include "Sala.h"

#include "Protocolo.h"

Sala::Sala(const std::string& id, const std::string& hora, const std::string& titulo)
    : _id(id), _hora(hora), _titulo(titulo),
      _titulares(protocolo::FILAS * protocolo::COLUMNAS, "") {
}

std::string Sala::id() const { return _id; }
std::string Sala::hora() const { return _hora; }
std::string Sala::titulo() const { return _titulo; }

bool Sala::butacaValida(const std::string& butaca) const {
    return protocolo::indiceButaca(butaca) != -1;
}

bool Sala::estaLibre(const std::string& butaca) const {
    return _titulares[protocolo::indiceButaca(butaca)].empty();
}

std::string Sala::titular(const std::string& butaca) const {
    return _titulares[protocolo::indiceButaca(butaca)];
}

void Sala::ocupar(const std::string& butaca, const std::string& nombre) {
    _titulares[protocolo::indiceButaca(butaca)] = nombre;
}

void Sala::liberar(const std::string& butaca) {
    _titulares[protocolo::indiceButaca(butaca)] = "";
}

std::string Sala::mapaPara(const std::string& nombre) const {
    std::string mapa;
    for (const std::string& t : _titulares) {
        if (t.empty()) mapa += protocolo::LIBRE;
        else if (t == nombre) mapa += protocolo::MIA;
        else mapa += protocolo::OCUPADA;
    }
    return mapa;
}

std::vector<DatosReserva> Sala::reservas() const {
    std::vector<DatosReserva> lista;
    for (int i = 0; i < (int)_titulares.size(); ++i) {
        if (!_titulares[i].empty()) {
            lista.push_back(DatosReserva{_id, protocolo::nombreButaca(i), _titulares[i]});
        }
    }
    return lista;
}
