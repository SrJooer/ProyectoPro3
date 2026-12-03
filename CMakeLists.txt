cmake_minimum_required(VERSION 3.16)

project(BrickBreaker VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia)

# Carpetas con los encabezados: así los #include son simples ("Pelota.h") sin importar la subcarpeta.
set(CARPETAS_FUENTE
    src/estructuras
    src/nucleo
    src/fisica
    src/tablero
    src/audio
    src/datos
    src/juego
    src/interfaz
)

qt_add_executable(BrickBreaker
    main.cpp
    recursos.qrc

    # Estructuras de datos hechas a mano (colas y pilas con punteros)
    src/estructuras/Cola.h
    src/estructuras/Pila.h

    # Configuración compartida
    src/nucleo/Constantes.h
    src/nucleo/TipoPowerUp.h
    src/nucleo/Niveles.h        src/nucleo/Niveles.cpp
    src/nucleo/Tema.h           src/nucleo/Tema.cpp
    src/nucleo/Assets.h
    src/nucleo/GestorImagenes.h   src/nucleo/GestorImagenes.cpp
    src/nucleo/FondoDecorativo.h  src/nucleo/FondoDecorativo.cpp
    src/nucleo/FondoVideo.h       src/nucleo/FondoVideo.cpp

    # Física (se ejecuta en un hilo secundario)
    src/fisica/Pelota.h         src/fisica/Pelota.cpp
    src/fisica/Proyectil.h      src/fisica/Proyectil.cpp
    src/fisica/MotorFisica.h    src/fisica/MotorFisica.cpp

    # Tablero: matriz de bloques, paleta, power-ups
    src/tablero/Bloque.h            src/tablero/Bloque.cpp
    src/tablero/MatrizBloques.h     src/tablero/MatrizBloques.cpp
    src/tablero/Paleta.h            src/tablero/Paleta.cpp
    src/tablero/PowerUp.h           src/tablero/PowerUp.cpp
    src/tablero/GestorEfectos.h     src/tablero/GestorEfectos.cpp
    src/tablero/VistasMoviles.h     src/tablero/VistasMoviles.cpp
    src/tablero/Sprite.h            src/tablero/Sprite.cpp

    # Audio
    src/audio/GestorAudio.h     src/audio/GestorAudio.cpp

    # Archivos de datos
    src/datos/RutasApp.h            src/datos/RutasApp.cpp
    src/datos/Ajustes.h             src/datos/Ajustes.cpp
    src/datos/GestorUsuarios.h      src/datos/GestorUsuarios.cpp
    src/datos/GestorPuntajes.h      src/datos/GestorPuntajes.cpp
    src/datos/GestorPartidas.h      src/datos/GestorPartidas.cpp

    # Reglas y pantalla del juego
    src/juego/Hud.h             src/juego/Hud.cpp
    src/juego/Partida.h         src/juego/Partida.cpp
    src/juego/ModoLibre.h       src/juego/ModoLibre.cpp
    src/juego/Juego.h           src/juego/Juego.cpp
    src/juego/MenuEnPartida.h   src/juego/MenuEnPartida.cpp

    # Pantallas de la aplicación
    src/interfaz/PantallaBase.h         src/interfaz/PantallaBase.cpp
    src/interfaz/MenuPrincipal.h        src/interfaz/MenuPrincipal.cpp
    src/interfaz/PaginaInicioSesion.h   src/interfaz/PaginaInicioSesion.cpp
    src/interfaz/PaginaRegistro.h       src/interfaz/PaginaRegistro.cpp
    src/interfaz/MenuJuego.h            src/interfaz/MenuJuego.cpp
    src/interfaz/PantallaNiveles.h      src/interfaz/PantallaNiveles.cpp
    src/interfaz/PantallaRanking.h      src/interfaz/PantallaRanking.cpp
    src/interfaz/PantallaTutorial.h     src/interfaz/PantallaTutorial.cpp
    src/interfaz/PantallaAjustes.h      src/interfaz/PantallaAjustes.cpp
    src/interfaz/VentanaPrincipal.h     src/interfaz/VentanaPrincipal.cpp
)

target_include_directories(BrickBreaker PRIVATE ${CARPETAS_FUENTE})
target_link_libraries(BrickBreaker PRIVATE Qt6::Widgets Qt6::Multimedia)
set_target_properties(BrickBreaker PROPERTIES WIN32_EXECUTABLE ON)

# La música y las imágenes NO van dentro del ejecutable (un .mp3 de decenas de MB compilado como
# recurso consumía varios GB de RAM, y así las imágenes se pueden reemplazar sin recompilar).
# Después de compilar se copian junto al .exe: Recursos/Musica, Recursos/Imagenes, Recursos/Fuentes y Recursos/Videos.
if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.26)
    set(COPIAR_CARPETA copy_directory_if_different)
else()
    set(COPIAR_CARPETA copy_directory)
endif()
foreach(CARPETA Musica Imagenes Fuentes Videos)
    add_custom_command(TARGET BrickBreaker POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E ${COPIAR_CARPETA}
                "${CMAKE_CURRENT_SOURCE_DIR}/Recursos/${CARPETA}"
                "$<TARGET_FILE_DIR:BrickBreaker>/Recursos/${CARPETA}"
        COMMENT "Copiando Recursos/${CARPETA} junto al ejecutable")
endforeach()

# Instalación (para armar el instalador): el ejecutable y las carpetas de recursos.
install(TARGETS BrickBreaker RUNTIME DESTINATION .)
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Recursos/Musica" DESTINATION Recursos)
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Recursos/Imagenes" DESTINATION Recursos)
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Recursos/Fuentes" DESTINATION Recursos)
install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/Recursos/Videos" DESTINATION Recursos)
