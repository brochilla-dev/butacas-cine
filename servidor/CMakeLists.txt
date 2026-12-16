# Capa de logica: el servidor. Usa la capa de datos.
add_executable(servidor
    main.cpp
    Servidor.h
    Servidor.cpp
    Conexion.h
    Conexion.cpp
    ListaClientes.h
    ListaClientes.cpp
    Cine.h
    Cine.cpp
    Sala.h
    Sala.cpp
)
target_link_libraries(servidor PRIVATE datos protocolo asio)
