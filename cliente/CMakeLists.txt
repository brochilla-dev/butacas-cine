# Capa de presentacion: el cliente de consola.
add_executable(cliente
    main.cpp
    ClienteCine.h
    ClienteCine.cpp
    Consola.h
    Consola.cpp
    EstadoCliente.h
    EstadoCliente.cpp
)
target_link_libraries(cliente PRIVATE protocolo asio)
