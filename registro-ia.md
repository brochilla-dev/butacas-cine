# Registro de uso de IA

Este registro es obligatorio. Una entrada por cada prompt hecho a una IA (ChatGPT, Claude, Copilot Chat, Gemini...) y por cada sugerencia de autocompletado con IA del IDE que se acepte (Copilot, IntelliCode, el de CLion...), en el orden en que se hicieron. Si el equipo no ha usado ninguna IA, escribidlo aqui.

---

## Entrada 1

- **Fecha:** 16/12/2026
- **Persona:** Nicolas
- **Herramienta:** Chat / Gemini
- **Por que se ha preguntado** (que problema o que duda habia): Al implementar `ClienteCine::enviar` y `ClienteCine::leerLinea`, no tenia claro como usar `asio::read_until` con `asio::dynamic_buffer` y como quitar `protocolo::FIN_LINEA` al extraer la linea sin perder lo siguiente del buffer.

- **Prompt** (copiado tal cual) o, si es autocompletado, **codigo sugerido** y que se ha cambiado de el:

```
En ClienteCine::leerLinea, como uso asio::read_until con dynamic_buffer( _buffer, MAX_LINEA ) y FIN_LINEA para sacar la linea limpia y borrar solo los bytes leidos?
```

- **Que se ha usado de la respuesta y que se ha descartado, y por que:** Se uso `asio::error_code` sin excepciones, `linea = _buffer.substr(0, n - protocolo::FIN_LINEA.size());` y `_buffer.erase(0, n);`. Se descarto limpiar todo `_buffer` con `clear()` porque se perderian bytes de un segundo mensaje que hubiera llegado en el mismo paquete TCP.

- **Como ha ayudado:** Permitio implementar el framing del cliente de forma segura sin perder mensajes seguidos del servidor.

- **Que concepto se ha aprendido o aclarado:** Que `read_until` devuelve el numero de bytes hasta el delimitador incluido, y que TCP puede entregar mas de una linea en una sola lectura.

---

## Entrada 2

- **Fecha:** 16/12/2026
- **Persona:** Nicolas
- **Herramienta:** Chat / Gemini
- **Por que se ha preguntado** (que problema o que duda habia): Al implementar el hilo receptor en `ClienteCine::ejecutar` y `ClienteCine::recibir`, habia dudas sobre como lanzar un metodo miembro de la clase en un `std::thread` y como esperar a que terminara al cerrar.

- **Prompt** (copiado tal cual) o, si es autocompletado, **codigo sugerido** y que se ha cambiado de el:

```
Como lanzo el metodo recibir() de ClienteCine en un hilo separado con std::thread, y como hago el join() al terminar ejecutar()?
```

- **Que se ha usado de la respuesta y que se ha descartado, y por que:** Se uso `std::thread hiloReceptor(&ClienteCine::recibir, this);` al iniciar la recepcion y `if (hiloReceptor.joinable()) { hiloReceptor.join(); }` al salir de `ejecutar()`. Se descarto hacer `detach()` porque el hilo principal debe esperar a que el receptor termine al recibir `BYE` o cerrarse el socket.

- **Como ha ayudado:** Permitio que el cliente lea ordenes del teclado y reciba avisos del servidor (`TAKEN`/`FREED`) de forma concurrente y cierre limpio al salir.

- **Que concepto se ha aprendido o aclarado:** Como pasar `this` al constructor de `std::thread` para ejecutar un metodo de instancia y la diferencia entre `join()` (cliente) y `detach()` (servidor).

---

## Entrada 3

- **Fecha:** 16/12/2026
- **Persona:** Nicolas
- **Herramienta:** Chat / Gemini
- **Por que se ha preguntado** (que problema o que duda habia): Al implementar `ListaClientes::anadir`, `quitar` y `difundir`, habia dudas sobre como evitar que dos clientes entraran con el mismo nombre a la vez y como enviar avisos a todos menos al autor.

- **Prompt** (copiado tal cual) o, si es autocompletado, **codigo sugerido** y que se ha cambiado de el:

```
En ListaClientes, por que anadir() tiene que comprobar si el nombre existe e insertarlo en el mapa bajo el mismo std::lock_guard, y que hace difundir() con el parametro excepto?
```

- **Que se ha usado de la respuesta y que se ha descartado, y por que:** Se uso `std::lock_guard<std::mutex> lk(_mutex)` en `anadir`, `quitar` y `difundir`. En `anadir` se comprueba `_clientes.find(nombre) != _clientes.end()` y se inserta sin soltar el mutex; en `difundir` se recorre el mapa llamando a `par.second->enviar(linea)` cuando `par.first != excepto`.

- **Como ha ayudado:** Garantizo que no pueda haber dos clientes conectados con el mismo nombre y que los avisos lleguen a todos menos al que hizo la reserva o cancelacion.

- **Que concepto se ha aprendido o aclarado:** Que comprobar y modificar un recurso compartido en dos llamadas separadas produce condiciones de carrera, y que `difundir` adquiere primero el mutex de `ListaClientes` y dentro el de `Conexion`.

---

## Entrada 4

- **Fecha:** 16/12/2026
- **Persona:** Nicolas
- **Herramienta:** Chat / Gemini
- **Por que se ha preguntado** (que problema o que duda habia): Al implementar el constructor de `Cine` y `Cine::guardar()`, habia dudas sobre como cargar sesiones y reservas iniciales y como juntar los vectores `s.reservas()` de todas las salas en uno solo.

- **Prompt** (copiado tal cual) o, si es autocompletado, **codigo sugerido** y que se ha cambiado de el:

```
En Cine::guardar(), como junto los vectores de DatosReserva que devuelve cada Sala::reservas() en un solo vector para pasarselo a _almacen.guardarReservas()?
```

- **Que se ha usado de la respuesta y que se ha descartado, y por que:** Se uso `todas.insert(todas.end(), deSala.begin(), deSala.end());` dentro de un bucle sobre `_salas`, y en el constructor se cargaron primero las sesiones con `emplace_back` y luego las reservas buscando cada sala por `id`. Se descarto tocar ficheros desde `Cine` directamente para respetar la capa de datos (`AlmacenFicheros`).

- **Como ha ayudado:** Permito cargar y persistir el estado de todas las sesiones en `bd/reservas.txt` al arrancar y despues de cada cambio.

- **Que concepto se ha aprendido o aclarado:** Como concatenar vectores en C++ con `insert` y como separar la logica de `Cine` de la persistencia en `AlmacenFicheros`.

---

## Entrada 5

- **Fecha:** 20/12/2026
- **Persona:** Nicolas
- **Herramienta:** Chat / Gemini
- **Por que se ha preguntado** (que problema o que duda habia): Al completar `Servidor` (constructor, `ejecutar` con `accept()`, `atender` y desconexiones), habia dudas sobre como mover el socket al `std::thread` y como asegurar que el cliente se quite de `ListaClientes` si cierra de golpe sin enviar `QUIT`.

- **Prompt** (copiado tal cual) o, si es autocompletado, **codigo sugerido** y que se ha cambiado de el:

```
En Servidor::ejecutar y Servidor::atender con Asio, por que hay que usar std::move(socket) al crear el std::thread con detach(), y como aseguro que se llame a _clientes.quitar(nombre) si el cliente se desconecta sin QUIT?
```

- **Que se ha usado de la respuesta y que se ha descartado, y por que:** Se uso `std::thread(&Servidor::atender, this, std::move(socket)).detach();` en `ejecutar()`, y en `atender()` se detecta el cierre de `leerLinea` para salir del bucle y llamar a `_clientes.quitar(nombre)` antes de que muera la `Conexion` local. Se descarto guardar punteros sin limpiar al salir del bucle porque provocaria accesos a memoria liberada en `difundir()`.

- **Como ha ayudado:** Evito caidas del servidor cuando un cliente cierra la ventana de golpe y aseguro la limpieza de `ListaClientes`.

- **Que concepto se ha aprendido o aclarado:** Que un `tcp::socket` no se puede copiar (solo mover con `std::move`) y que `Conexion` vive en el stack del hilo de `atender`, por lo que hay que quitarla de `ListaClientes` antes de que termine el hilo.

---

## Entrada 6

- **Fecha:** 29/12/2026
- **Persona:** Nacho
- **Herramienta:** Gemini / Chat
- **Por que se ha preguntado** (que problema o que duda habia): Antes de tocar el proyecto del cine estaba repasando los ejercicios de clase en CLion y no entendia bien por que en el destructor de una clase pasada por valor morian dos objetos, ni como funcionaba `std::lock_guard` respecto a `lock()` y `unlock()`.

- **Prompt** (copiado tal cual) o, si es autocompletado, **codigo sugerido** y que se ha cambiado de el:

```
Por que al pasar un objeto Robot por valor a una funcion se llama dos veces al destructor y con & solo una? Y como funciona std::lock_guard en comparacion con lock() y unlock()?
```

- **Que se ha usado de la respuesta y que se ha descartado, y por que:** Se uso la explicacion del paso por referencia (`&`) para evitar copias y el concepto de RAII de `std::lock_guard` (coge el mutex en el constructor y lo suelta automaticamente en el destructor al salir del ambito). Se descarto usar `lock()` y `unlock()` manuales porque las normas del proyecto obligan a usar `std::lock_guard`.

- **Como ha ayudado:** Me aclaro la base de constructores/destructores y RAII antes de empezar a programar `Cine::reservar` y `Cine::cancelar`.

- **Que concepto se ha aprendido o aclarado:** El funcionamiento del paso por valor vs referencia en C++ y que `std::lock_guard` evita olvidarse de soltar un mutex cuando hay varios `return` en una funcion.

---

## Entrada 7

- **Fecha:** 30/12/2026
- **Persona:** Nacho
- **Herramienta:** Gemini
- **Por que se ha preguntado** (que problema o que duda habia): Al empezar `Cine::reservar` y `Cine::cancelar` tenia dudas sobre si hacia falta un mutex por sala o un unico mutex para todo el cine, y por que habia que hacer dos bucles `for`.

- **Prompt** (copiado tal cual) o, si es autocompletado, **codigo sugerido** y que se ha cambiado de el:

```
En Cine::reservar y Cine::cancelar, por que no puedo soltar el mutex entre comprobar las butacas y ocuparlas, y donde hay que llamar a guardar()?
```

- **Que se ha usado de la respuesta y que se ha descartado, y por que:** Se uso `std::lock_guard<std::mutex> lock(_mutex)` al principio de cada metodo, `if` tradicionales para comprobar sesion y numero de butacas (1 a `protocolo::MAX_BUTACAS`), una primera pasada de validacion y una segunda pasada para ocupar/liberar y llamar a `guardar()`. Se descarto sintaxis abreviada en una sola linea para mantener el estilo claro visto en clase.

- **Como ha ayudado:** Dejo clara la estructura de `Cine::reservar` y `Cine::cancelar` cumpliendo el requisito de "todo o nada" y protegiendo la escritura en `reservas.txt`.

- **Que concepto se ha aprendido o aclarado:** Que comprobar, modificar y guardar en disco deben ocurrir dentro de la misma seccion critica bajo el mismo mutex para evitar condiciones de carrera entre hilos.

---

## Entrada 8

- **Fecha:** 30/12/2026
- **Persona:** Nacho
- **Herramienta:** Gemini / Chat
- **Por que se ha preguntado** (que problema o que duda habia): Al pasar a `Servidor::tratarPeticion` para hacer `RESERVE` y `CANCEL`, no sabia como sacar la lista de butacas de `partes` ni por que `CANCEL` devuelve `NoEsTuya` tambien cuando la butaca esta libre.

- **Prompt** (copiado tal cual) o, si es autocompletado, **codigo sugerido** y que se ha cambiado de el:

```
Como saco las butacas a partir del segundo elemento de partes con Protocolo.h, y como compruebo en cancelar si una butaca es del usuario o esta libre?
```

- **Que se ha usado de la respuesta y que se ha descartado, y por que:** Se uso `protocolo::resto(partes, 2)` para obtener el vector de butacas, `protocolo::unir(butacas)` para montar la respuesta `OK`, y `_salas[indice].titular(b) != nombre` para detectar tanto si es de otro usuario como si esta libre (`""`).

- **Como ha ayudado:** Evito escribir bucles manuales para trocear o unir cadenas del protocolo y aseguro que `textoError` devolviera `NOT_YOURS` en ambos casos.

- **Que concepto se ha aprendido o aclarado:** Reutilizar las funciones de la biblioteca `protocolo` (`partir`, `resto`, `unir`) y el contrato de `Sala::titular`.

---

## Entrada 9

- **Fecha:** 30/12/2026
- **Persona:** Nacho
- **Herramienta:** Gemini
- **Por que se ha preguntado** (que problema o que duda habia): Al terminar `RESERVE` y `CANCEL` en `Servidor::tratarPeticion`, no tenia claro por que la difusion de `TAKEN` y `FREED` con `_clientes.difundir` se hace en `Servidor` y no dentro de `Cine`.

- **Prompt** (copiado tal cual) o, si es autocompletado, **codigo sugerido** y que se ha cambiado de el:

```
Por que en Servidor::tratarPeticion hay que esperar a que termine Cine::reservar o Cine::cancelar para llamar a _clientes.difundir con TAKEN y FREED?
```

- **Que se ha usado de la respuesta y que se ha descartado, y por que:** Se uso el flujo: llamar primero a `_cine.reservar`/`cancelar`, devolver `textoError` si falla, enviar `OK` al cliente y despues llamar a `_clientes.difundir(...)` con `TAKEN` o `FREED`. Se descarto pasar `ListaClientes` dentro de `Cine` para respetar la separacion de clases y el orden de los mutex.

- **Como ha ayudado:** Cumplio el requisito de concurrencia "Nunca dos mutex del reves" al integrar `RESERVE` y `CANCEL`.

- **Que concepto se ha aprendido o aclarado:** Como evitar interbloqueos (deadlocks) manteniendo un orden estricto de adquisicion de mutex y no reteniendo el mutex de `Cine` mientras se envia por red.

---

## Entrada 10

- **Fecha:** 30/12/2026
- **Persona:** Nacho
- **Herramienta:** Chat / Gemini
- **Por que se ha preguntado** (que problema o que duda habia): Al revisar las ordenes `reservar` y `cancelar` en `ClienteCine::tratarOrden`, queria confirmar que validaciones deben ir en el cliente y cuales en el servidor segun la arquitectura de tres capas.

- **Prompt** (copiado tal cual) o, si es autocompletado, **codigo sugerido** y que se ha cambiado de el:

```
En ClienteCine::tratarOrden, que comprobaciones tiene sentido hacer al escribir reservar o cancelar antes de enviarlo por TCP al servidor?
```

- **Que se ha usado de la respuesta y que se ha descartado, y por que:** Se mantuvo comprobar sesion elegida y al menos una butaca, y se anadio la comprobacion local de `argumentos.size() > protocolo::MAX_BUTACAS` para avisar rapido en consola. Se descarto comprobar en el cliente si la butaca esta libre u ocupada porque esa regla pertenece a `Cine`.

- **Como ha ayudado:** Dejo clara la responsabilidad de la capa de presentacion (`ClienteCine`) frente a la de logica (`Cine`).

- **Que concepto se ha aprendido o aclarado:** Que la capa de presentacion solo valida formato basico para ayudar al usuario, mientras que el servidor (`Cine`) es la unica fuente de verdad.
