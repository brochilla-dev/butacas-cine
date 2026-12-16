#pragma once

#include <mutex>
#include <string>

// Unica forma de escribir en pantalla en el cliente.
// La usan los dos hilos; el mutex evita que un mapa salga mezclado con otro texto.
class Consola {
public:
    // Escribe el texto y un salto de linea.
    void escribir(const std::string& texto);

    // Dibuja el mapa: la cabecera y debajo la sala con numeros y letras.
    // "mapa" tiene filas * columnas caracteres ('.', 'X' o 'M').
    void dibujarMapa(const std::string& cabecera, const std::string& mapa,
                     int filas, int columnas);

private:
    std::mutex _mutex;   // protege std::cout
};
