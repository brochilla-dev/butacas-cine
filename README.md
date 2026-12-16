# Cine: proyecto base

Proyecto base del trabajo en equipo de los Temas 10 a 13. Compila tal como esta, pero los metodos estan vacios: hay que programarlos siguiendo el enunciado.

## Que hay

- `protocolo/`: tokens del protocolo y funciones para pasar de texto a datos (ya hecho).
- `datos/`: capa de datos (biblioteca `datos`).
- `servidor/`: capa de logica (ejecutable `servidor`).
- `cliente/`: capa de presentacion (ejecutable `cliente`).
- `prueba_carrera/`: prueba de la condicion de carrera (ejecutable `prueba_carrera`).
- `externo/asio/`: la biblioteca Asio (solo cabeceras). No hay que tocarla.
- `bd/`: la "base de datos" del cine: `sesiones.txt` y, cuando se reserve algo, `reservas.txt`.
- `memoria.md`: plantilla de la memoria que hay que entregar.
- `registro-ia.md`: plantilla del registro de uso de IA (un apartado por cada prompt).

Ya estan hechos: los `main.cpp`, `protocolo/`, `cliente/Ordenes.h`, la capa de datos (`AlmacenFicheros` y `BuscadorDatos`), `prueba_carrera`, `Consola` y casi todo `ClienteCine`, y los metodos marcados como `YA HECHO`. Lo que queda es el framing (leer y enviar lineas), la concurrencia y la logica: `Conexion`, `Servidor`, `ListaClientes`, `Cine`, `EstadoCliente` y, en `ClienteCine`, el framing y el hilo receptor. Los `TODO` del codigo indican donde.

## Compilar

Abrir la carpeta `cine` en Visual Studio (Archivo > Abrir > Carpeta) o en cualquier IDE con CMake. Desde la linea de comandos:

```
cmake -S . -B build
cmake --build build
```

## Ejecutar

1. Arrancar el servidor: `servidor` (puerto 5555) o `servidor 6000`.
2. Arrancar uno o varios clientes: `cliente` (127.0.0.1:5555) o `cliente 192.168.1.20 6000`.
3. Con el servidor en marcha: `prueba_carrera` (20 hilos) o `prueba_carrera 200`.

## Donde estan los ficheros de datos

`sesiones.txt` y `reservas.txt` estan en `bd/`. El servidor encuentra esa carpeta solo (clase `BuscadorDatos`, en `datos/`), se ejecute desde Visual Studio, Visual Studio Code, CLion, Xcode o la linea de comandos, en Windows, Linux o macOS. Al arrancar escribe `Datos en: ...` con la carpeta que usa.

Si no la encuentra, muestra las carpetas que ha probado. En ese caso, o para usar otra carpeta, se puede indicar con la variable de entorno `CINE_DATOS`.
