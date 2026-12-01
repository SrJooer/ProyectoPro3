cmake_minimum_required(VERSION 3.16)

project(BrickBreaker VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia)

qt_add_executable(BrickBreaker
    main.cpp
    Bloque.h Bloque.cpp
    Constantes.h
    gestorusuarios.h gestorusuarios.cpp
    HiloMusica.h HiloMusica.cpp
    Juego.h Juego.cpp
    MatrizBloques.h MatrizBloques.cpp
    MenuJuego.h MenuJuego.cpp
    MenuPrincipal.h MenuPrincipal.cpp
    PaginaInicioSesion.h PaginaInicioSesion.cpp
    paginaregistro.h paginaregistro.cpp
    Paleta.h Paleta.cpp
    Pelota.h Pelota.cpp
    Presets.h
    recursos.qrc
)

target_link_libraries(BrickBreaker PRIVATE Qt6::Widgets Qt6::Multimedia)
