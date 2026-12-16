#pragma once

#include <string>

// Las ordenes que escribe la persona usuaria en el cliente (apartado "Ordenes del cliente").
// YA ESTA HECHO.
namespace ordenes {

inline const std::string SESIONES = "sesiones";   // sesiones          -> SESSIONS
inline const std::string VER = "ver";             // ver S1            -> MAP S1
inline const std::string RESERVAR = "reservar";   // reservar F5 F6    -> RESERVE <actual> F5 F6
inline const std::string CANCELAR = "cancelar";   // cancelar F5       -> CANCEL <actual> F5
inline const std::string SALIR = "salir";         // salir             -> QUIT

}  // namespace ordenes
