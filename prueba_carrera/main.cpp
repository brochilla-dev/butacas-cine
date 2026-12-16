// Prueba de la condicion de carrera.
// Uso: prueba_carrera [hilos] [servidor] [puerto]   (por defecto, 20, 127.0.0.1 y 5555)
// El servidor tiene que estar en marcha y la butaca A1 de S1 libre.
#include <exception>
#include <iostream>
#include <string>

#include "PruebaCarrera.h"

int main(int argc, char* argv[]) {
    int hilos = 20;
    std::string servidor = "127.0.0.1";
    unsigned short puerto = 5555;
    if (argc > 1) hilos = std::stoi(argv[1]);
    if (argc > 2) servidor = argv[2];
    if (argc > 3) puerto = (unsigned short)std::stoi(argv[3]);

    try {
        PruebaCarrera prueba(servidor, puerto, hilos);
        prueba.ejecutar();
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
