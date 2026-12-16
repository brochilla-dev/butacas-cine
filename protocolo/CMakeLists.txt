# Protocolo: tokens y conversiones de texto, comunes a servidor, cliente y prueba_carrera.
add_library(protocolo
    Protocolo.h
    Protocolo.cpp
)
target_include_directories(protocolo PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
