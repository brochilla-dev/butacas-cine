# Capa de datos: biblioteca que solo sabe leer y escribir los ficheros.
add_library(datos
    AlmacenFicheros.h
    AlmacenFicheros.cpp
    BuscadorDatos.h
    BuscadorDatos.cpp
)
target_include_directories(datos PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Ruta absoluta de la carpeta bd/ del proyecto, para que BuscadorDatos la encuentre
# aunque el IDE ejecute el servidor desde otra carpeta.
target_compile_definitions(datos PRIVATE CINE_CARPETA_DATOS="${CMAKE_SOURCE_DIR}/bd")
