#include "BuscadorDatos.h"

#include <cstdlib>

#if defined(_WIN32)
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <windows.h>
#elif defined(__APPLE__)
    #include <cstdint>
    #include <mach-o/dyld.h>
#endif

BuscadorDatos::BuscadorDatos(const std::string& fichero) : _fichero(fichero) {
}

std::vector<std::filesystem::path> BuscadorDatos::probadas() const {
    return _probadas;
}

bool BuscadorDatos::contiene(const std::filesystem::path& carpeta) {
    if (carpeta.empty()) return false;
    _probadas.push_back(carpeta);
    std::error_code error;   // sin excepciones: una carpeta sin permisos no es un error
    return std::filesystem::is_regular_file(carpeta / _fichero, error);
}

std::filesystem::path BuscadorDatos::subirDesde(const std::filesystem::path& inicio) {
    std::filesystem::path carpeta = inicio;
    for (int nivel = 0; nivel <= 6 && !carpeta.empty(); ++nivel) {
        if (contiene(carpeta / "bd")) return carpeta / "bd";
        if (contiene(carpeta)) return carpeta;
        std::filesystem::path superior = carpeta.parent_path();
        if (superior == carpeta) break;   // ya estamos en la raiz (C:\ o /)
        carpeta = superior;
    }
    return std::filesystem::path();
}

std::filesystem::path BuscadorDatos::variableEntorno() {
#if defined(_WIN32)
    // Version ancha del API de Windows: admite rutas con tildes o enes.
    std::vector<wchar_t> valor(32768);
    DWORD n = GetEnvironmentVariableW(L"CINE_DATOS", valor.data(), (DWORD)valor.size());
    if (n == 0 || n >= valor.size()) return std::filesystem::path();
    return std::filesystem::path(valor.data());
#else
    const char* valor = std::getenv("CINE_DATOS");
    if (valor == nullptr) return std::filesystem::path();
    return std::filesystem::path(valor);
#endif
}

std::filesystem::path BuscadorDatos::carpetaEjecutable() {
    std::error_code error;
#if defined(_WIN32)
    std::vector<wchar_t> ruta(32768);
    DWORD n = GetModuleFileNameW(nullptr, ruta.data(), (DWORD)ruta.size());
    if (n == 0 || n >= ruta.size()) return std::filesystem::path();
    return std::filesystem::path(ruta.data()).parent_path();
#elif defined(__APPLE__)
    std::uint32_t tamano = 0;
    _NSGetExecutablePath(nullptr, &tamano);   // primero pregunta el tamano
    std::vector<char> ruta(tamano + 1, '\0');
    if (_NSGetExecutablePath(ruta.data(), &tamano) != 0) return std::filesystem::path();
    std::filesystem::path real = std::filesystem::canonical(ruta.data(), error);
    if (error) return std::filesystem::path();
    return real.parent_path();
#else
    std::filesystem::path real = std::filesystem::read_symlink("/proc/self/exe", error);
    if (error) return std::filesystem::path();
    return real.parent_path();
#endif
}

std::filesystem::path BuscadorDatos::buscar() {
    _probadas.clear();

    // 1. Variable de entorno CINE_DATOS.
    std::filesystem::path elegida = variableEntorno();
    if (contiene(elegida)) return elegida;

    // 2. Carpeta bd/ del proyecto. CMake define CINE_CARPETA_DATOS con su ruta absoluta
    //    (ver datos/CMakeLists.txt). Sirve mientras no se mueva el proyecto de sitio.
#ifdef CINE_CARPETA_DATOS
    std::filesystem::path proyecto = std::filesystem::u8path(CINE_CARPETA_DATOS);
    if (contiene(proyecto)) return proyecto;
#endif

    // 3. Carpeta actual y superiores. Cubre ejecutar desde la carpeta del proyecto
    //    o desde la carpeta de compilacion (build/, out/build/x64-Debug/, cmake-build-debug/...).
    std::error_code error;
    std::filesystem::path actual = std::filesystem::current_path(error);
    if (!error) {
        std::filesystem::path encontrada = subirDesde(actual);
        if (!encontrada.empty()) return encontrada;
    }

    // 4. Carpeta del ejecutable y superiores. Cubre los IDE que ejecutan
    //    desde otra carpeta y el caso de haber movido el proyecto tras compilar.
    std::filesystem::path encontrada = subirDesde(carpetaEjecutable());
    if (!encontrada.empty()) return encontrada;

    return std::filesystem::path();
}
