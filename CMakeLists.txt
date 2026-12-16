cmake_minimum_required(VERSION 3.16)
project(Cine CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Visual Studio: los ficheros fuente y las cadenas estan en UTF-8.
if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Threads REQUIRED)

# Asio (solo cabeceras), copiado en externo/asio/include.
# Cualquier programa que enlace con "asio" recibe las cabeceras y la configuracion.
add_library(asio INTERFACE)
target_include_directories(asio INTERFACE ${CMAKE_SOURCE_DIR}/externo/asio/include)
target_compile_definitions(asio INTERFACE ASIO_STANDALONE)
if(WIN32)
    # Windows: version minima (Windows 10) y bibliotecas de sockets.
    # Visual Studio las enlaza solo; MinGW (CLion, VS Code) las necesita aqui.
    target_compile_definitions(asio INTERFACE _WIN32_WINNT=0x0A00)
    target_link_libraries(asio INTERFACE ws2_32 mswsock)
endif()
target_link_libraries(asio INTERFACE Threads::Threads)

# El protocolo comun, las tres capas y la prueba, cada uno en su subdirectorio.
add_subdirectory(protocolo)
add_subdirectory(datos)
add_subdirectory(servidor)
add_subdirectory(cliente)
add_subdirectory(prueba_carrera)
