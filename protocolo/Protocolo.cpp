#include "Protocolo.h"

#include <cctype>
#include <sstream>

namespace protocolo {

std::vector<std::string> partir(const std::string& linea) {
    std::vector<std::string> partes;
    std::istringstream entrada(linea);   // >> separa por espacios y se salta los repetidos
    std::string palabra;
    while (entrada >> palabra) partes.push_back(palabra);   // tambien se salta '\r'
    return partes;
}

std::string unir(const std::vector<std::string>& partes) {
    std::string texto;
    for (std::size_t i = 0; i < partes.size(); ++i) {
        if (i > 0) texto += SEPARADOR;
        texto += partes[i];
    }
    return texto;
}

std::vector<std::string> resto(const std::vector<std::string>& partes, std::size_t desde) {
    if (desde >= partes.size()) return std::vector<std::string>();
    return std::vector<std::string>(partes.begin() + desde, partes.end());
}

int indiceButaca(const std::string& butaca) {
    // Una letra de fila y un numero de 1 o 2 cifras, sin ceros delante: A1, F5, H10.
    if (butaca.size() < 2 || butaca.size() > 3) return -1;
    int fila = butaca[0] - 'A';
    if (fila < 0 || fila >= FILAS) return -1;
    if (butaca[1] == '0') return -1;
    int numero = 0;
    for (std::size_t i = 1; i < butaca.size(); ++i) {
        if (butaca[i] < '0' || butaca[i] > '9') return -1;
        numero = numero * 10 + (butaca[i] - '0');
    }
    if (numero < 1 || numero > COLUMNAS) return -1;
    return fila * COLUMNAS + (numero - 1);
}

std::string nombreButaca(int indice) {
    char fila = (char)('A' + indice / COLUMNAS);
    return std::string(1, fila) + std::to_string(indice % COLUMNAS + 1);
}

std::string mayusculas(const std::string& texto) {
    std::string resultado = texto;
    for (char& c : resultado) c = (char)std::toupper((unsigned char)c);
    return resultado;
}

std::string minusculas(const std::string& texto) {
    std::string resultado = texto;
    for (char& c : resultado) c = (char)std::tolower((unsigned char)c);
    return resultado;
}

}  // namespace protocolo
