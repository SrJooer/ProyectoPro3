cmake_minimum_required(VERSION 3.16)

project(BrickBreaker VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
    main.cpp
    Constantes.h
    Presets.h
    Bloque.h        Bloque.cpp
    MatrizBloques.h MatrizBloques.cpp
    Pelota.h        Pelota.cpp
    Paleta.h        Paleta.cpp
    Juego.h         Juego.cpp
)

add_executable(BrickBreaker ${PROJECT_SOURCES}
    MenuPrincipal.h MenuPrincipal.cpp
    GestorUsuarios.h GestorUsuarios.cpp
    PaginaRegistro.h PaginaRegistro.cpp
    PaginaInicioSesion.h PaginaInicioSesion.cpp
    MenuJuego.h MenuJuego.cpp)
set_target_properties(BrickBreaker PROPERTIES WIN32_EXECUTABLE ON)
target_link_libraries(BrickBreaker PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
