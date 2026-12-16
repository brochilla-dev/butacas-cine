#pragma once

#include <filesystem>
#include <string>
#include <vector>

// Encuentra la carpeta bd/ con los ficheros del cine (sesiones.txt y reservas.txt),
// se ejecute el servidor desde donde se ejecute: Visual Studio, Visual Studio Code,
// CLion, Xcode o la linea de comandos, en Windows, Linux o macOS.
//
// Busca una carpeta que contenga el fichero indicado, en este orden:
//   1. La variable de entorno CINE_DATOS, si existe (permite elegir otra carpeta).
//   2. La carpeta bd/ del proyecto, cuya ruta pone CMake al compilar.
//   3. La carpeta actual y las que estan por encima (con y sin bd/).
//   4. La carpeta del ejecutable y las que estan por encima (con y sin bd/).
class BuscadorDatos {
public:
    // "fichero" es el que tiene que existir en la carpeta, por ejemplo "sesiones.txt".
    explicit BuscadorDatos(const std::string& fichero);

    // Devuelve la carpeta encontrada, o una ruta vacia si no esta en ningun sitio.
    std::filesystem::path buscar();

    // Las carpetas que se han probado en la ultima busqueda, para mostrarlas si falla.
    std::vector<std::filesystem::path> probadas() const;

private:
    // true si "carpeta" contiene el fichero. La anade a _probadas.
    bool contiene(const std::filesystem::path& carpeta);

    // Prueba "inicio" y sus carpetas superiores (hasta 6 niveles), con y sin bd/.
    // Devuelve la primera que contiene el fichero, o una ruta vacia.
    std::filesystem::path subirDesde(const std::filesystem::path& inicio);

    // Carpeta donde esta el ejecutable (depende del sistema operativo).
    std::filesystem::path carpetaEjecutable();

    // Valor de la variable de entorno CINE_DATOS, o una ruta vacia.
    std::filesystem::path variableEntorno();

    std::string _fichero;
    std::vector<std::filesystem::path> _probadas;
};
