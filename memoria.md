# Memoria del trabajo: servidor de reserva de butacas

Equipo:

-Marc SANCHIS ALCOVER
-Enrique COMES RODRIGUEZ
-Pourya SALMANNEZHAD
-Jorge Nicolas SALAZAR ESCOBAR
-Ignacio CATALÁ BROSETA

## 1. Registro de sesiones

| Fecha | Duracion | Asistentes | Comentarios / Trabajo realizado |
| --- | --- | --- | --- |
| 16/12/2026 | 1 hora | Quique, Nacho, Nicolás, Marc | Hemos creado el repositorio en GitHub y subida del código base inicial del proyecto. |


## 2. Prueba de la carrera

```
(pegar aqui la salida de prueba_carrera)
```

Por que solo un cliente consigue la butaca:

## 3. Por que los avisos se envian despues de soltar el mutex de Cine

Los avisos (`TAKEN` y `FREED`) se envian mediante `ListaClientes::difundir()` **despues** de liberar `Cine::_mutex` por tres razones principales de concurrencia:

1. **Evitar interbloqueos (*deadlocks*)**: `Cine::_mutex` protege el estado de las salas y `reservas.txt`, mientras que `ListaClientes::difundir()` adquiere `ListaClientes::_mutex` y, para cada cliente, `Conexion::_mutexEnvio`. Anidar ambos bloqueos aumenta el riesgo de *deadlock* si en algun punto se toman en orden inverso. Soltar `Cine::_mutex` antes de difundir mantiene una jerarquia de bloqueos simple y segura.
2. **No bloquear el cine durante E/S de red**: Enviar datos por TCP a otros clientes es una operacion potencialmente lenta o bloqueante (por ejemplo, si un cliente tiene una conexion lenta o esta colgado). Si `Cine::_mutex` permaneciera cogido durante el envio, todos los demas clientes quedarian parados sin poder consultar sesiones, ver el mapa, reservar ni cancelar butacas.
3. **Reducir la seccion critica al minimo**: Dentro de `Cine::_mutex` solo se realiza el trabajo que exige exclusion mutua y atomicidad (comprobar y modificar el estado de `Sala`, y persistir las reservas). La notificacion a otros usuarios no necesita ese mutex, ya que los mensajes se generan a partir de la operacion ya confirmada.

Ademas, en el cliente se aplica la misma idea con `EstadoCliente`: un `std::mutex` protege `_sesion`, `_mapa` y `_sesiones` para evitar condiciones de carrera entre el hilo principal (que lee la sesion actual al enviar `RESERVE`/`CANCEL`) y el hilo receptor (que actualiza el estado al recibir `SESSION`, `MAP`, `OK`, `TAKEN` y `FREED`), devolviendo siempre copias de los datos.
