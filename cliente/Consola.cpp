#include "Consola.h"

#include <iostream>

void Consola::escribir(const std::string& texto) {
    std::lock_guard<std::mutex> lk(_mutex);
    std::cout << texto << std::endl;
}

void Consola::dibujarMapa(const std::string& cabecera, const std::string& mapa,
                          int filas, int columnas) {
    // Se prepara todo el dibujo y se escribe de una vez, con el mutex cogido.
    std::string dibujo = cabecera + "\n     ";
    for (int c = 1; c <= columnas; ++c) dibujo += std::to_string(c) + " ";
    dibujo += "\n";
    for (int f = 0; f < filas; ++f) {
        dibujo += "  ";
        dibujo += (char)('A' + f);
        dibujo += "  ";
        for (int c = 0; c < columnas; ++c) {
            dibujo += mapa[f * columnas + c];
            dibujo += " ";
        }
        dibujo += "\n";
    }
    std::lock_guard<std::mutex> lk(_mutex);
    std::cout << dibujo << std::flush;
}
