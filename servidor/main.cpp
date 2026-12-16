// Servidor de reserva de butacas.
// Uso: servidor [puerto]      (por defecto, 5555)
// Los ficheros sesiones.txt y reservas.txt estan en la carpeta bd/ del proyecto.
// BuscadorDatos la encuentra aunque el IDE ejecute el servidor desde otra carpeta.
#include <exception>
#include <filesystem>
#include <iostream>
#include <string>

#include "AlmacenFicheros.h"
#include "BuscadorDatos.h"
#include "Cine.h"
#include "Servidor.h"

int main(int argc, char* argv[]) {
    unsigned short puerto = 5555;
    if (argc > 1) puerto = (unsigned short)std::stoi(argv[1]);

    try {
        BuscadorDatos buscador("sesiones.txt");
        std::filesystem::path carpeta = buscador.buscar();
        if (carpeta.empty()) {
            std::cout << "No se encuentra sesiones.txt. Carpetas probadas:" << std::endl;
            for (const std::filesystem::path& p : buscador.probadas()) {
                std::cout << "  " << p.u8string() << std::endl;
            }
            std::cout << "Solucion: poner la ruta de la carpeta en la variable de entorno CINE_DATOS."
                      << std::endl;
            return 1;
        }
        std::cout << "Datos en: " << carpeta.u8string() << std::endl;

        AlmacenFicheros almacen(carpeta / "sesiones.txt", carpeta / "reservas.txt");
        Cine cine(almacen);
        Servidor servidor(puerto, cine);
        std::cout << "Servidor escuchando en el puerto " << puerto << std::endl;
        servidor.ejecutar();
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
