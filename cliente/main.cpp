// Cliente de consola del cine.
// Uso: cliente [servidor] [puerto]      (por defecto, 127.0.0.1 y 5555)
#include <exception>
#include <iostream>
#include <string>

#include "ClienteCine.h"

int main(int argc, char* argv[]) {
    std::string servidor = "127.0.0.1";
    unsigned short puerto = 5555;
    if (argc > 1) servidor = argv[1];
    if (argc > 2) puerto = (unsigned short)std::stoi(argv[2]);

    try {
        ClienteCine cliente(servidor, puerto);
        cliente.ejecutar();
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
