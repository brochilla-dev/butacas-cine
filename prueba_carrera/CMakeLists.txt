# Prueba de la condicion de carrera: muchos clientes piden la misma butaca a la vez.
add_executable(prueba_carrera
    main.cpp
    PruebaCarrera.h
    PruebaCarrera.cpp
)
target_link_libraries(prueba_carrera PRIVATE protocolo asio)
