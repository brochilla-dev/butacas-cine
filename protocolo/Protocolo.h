#pragma once

#include <cstddef>
#include <string>
#include <vector>

// Lo que comparten servidor, cliente y prueba_carrera sobre el protocolo:
// las palabras clave (tokens) y las funciones para pasar de texto a datos y al reves.
// YA ESTA HECHO: no hay que programar nada aqui.
// Lo unico del protocolo que queda por hacer es el framing (leer y enviar lineas).
namespace protocolo {

// ---- Framing ---------------------------------------------------------------
inline const std::string FIN_LINEA = "\n";      // cada mensaje termina en un salto de linea
inline const std::size_t MAX_LINEA = 200;       // caracteres como mucho, con el salto de linea
inline const std::string SEPARADOR = " ";       // entre las partes de un mensaje

// ---- Peticiones del cliente -----------------------------------------------
inline const std::string HELLO = "HELLO";       // HELLO nombre
inline const std::string SESSIONS = "SESSIONS"; // SESSIONS
inline const std::string MAP = "MAP";           // MAP S1
inline const std::string RESERVE = "RESERVE";   // RESERVE S1 F5 F6
inline const std::string CANCEL = "CANCEL";     // CANCEL S1 F5
inline const std::string QUIT = "QUIT";         // QUIT

// ---- Respuestas del servidor ----------------------------------------------
inline const std::string WELCOME = "WELCOME";   // WELCOME nombre
inline const std::string SESSION = "SESSION";   // SESSION S1 18:00 Pelicula 1
inline const std::string END = "END";           // fin de la lista de sesiones
                                                // MAP S1 <80 caracteres> (mismo token que la peticion)
inline const std::string OK = "OK";             // OK RESERVE S1 F5 F6 / OK CANCEL S1 F5
inline const std::string BYE = "BYE";           // respuesta a QUIT
// Se llama ERR y no ERROR porque en Windows ERROR ya es una macro.
inline const std::string ERR = "ERROR";         // ERROR <codigo> [detalle]

// ---- Avisos del servidor --------------------------------------------------
inline const std::string TAKEN = "TAKEN";       // TAKEN S1 F5 F6 (tambien es un codigo de error)
inline const std::string FREED = "FREED";       // FREED S1 F5

// ---- Codigos de error -----------------------------------------------------
inline const std::string BAD_COMMAND = "BAD_COMMAND";
inline const std::string NO_NAME = "NO_NAME";
inline const std::string NAME_TAKEN = "NAME_TAKEN";
inline const std::string NO_SESSION = "NO_SESSION";
inline const std::string BAD_SEAT = "BAD_SEAT";
// TAKEN: el mismo token que el aviso
inline const std::string NOT_YOURS = "NOT_YOURS";

// ---- La sala y el mapa ----------------------------------------------------
inline const int FILAS = 8;                     // A ... H
inline const int COLUMNAS = 10;                 // 1 ... 10
inline const std::size_t MAX_BUTACAS = 4;       // por peticion RESERVE o CANCEL
inline const std::string LIBRE = ".";           // simbolos del mapa (un caracter cada uno)
inline const std::string OCUPADA = "X";
inline const std::string MIA = "M";

// ---- Funciones de texto a datos y de datos a texto ------------------------

// Separa una linea en sus partes: "RESERVE S1 F5" -> {"RESERVE", "S1", "F5"}.
// Ignora los espacios repetidos y un '\r' final (clientes de Windows).
std::vector<std::string> partir(const std::string& linea);

// Lo contrario: {"RESERVE", "S1", "F5"} -> "RESERVE S1 F5".
std::string unir(const std::vector<std::string>& partes);

// Las partes desde la posicion "desde" hasta el final.
// resto({"RESERVE", "S1", "F5", "F6"}, 2) -> {"F5", "F6"}. Vacio si no hay tantas.
std::vector<std::string> resto(const std::vector<std::string>& partes, std::size_t desde);

// Posicion de una butaca en el mapa: "A1" -> 0, "A10" -> 9, "B1" -> 10, "H10" -> 79.
// Devuelve -1 si esta mal escrita o no existe en la sala.
int indiceButaca(const std::string& butaca);

// Lo contrario: 0 -> "A1", 79 -> "H10".
std::string nombreButaca(int indice);

// Pasa a mayusculas o a minusculas (para las ordenes y butacas que escribe la persona).
std::string mayusculas(const std::string& texto);
std::string minusculas(const std::string& texto);

}  // namespace protocolo
