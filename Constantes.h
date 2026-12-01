#ifndef CONSTANTES_H
#define CONSTANTES_H

namespace Const {

constexpr int ANCHO     = 800;
constexpr int ALTO      = 600;
constexpr int ZONA_HUD  = 36;

constexpr int    FILAS         = 6;
constexpr int    COLUMNAS      = 10;
constexpr double BLOQUE_ANCHO  = 70;
constexpr double BLOQUE_ALTO   = 24;
constexpr double BLOQUE_SEP    = 4;
constexpr double GRILLA_X      = 32;
constexpr double GRILLA_Y      = 70;

constexpr double PALETA_ANCHO  = 110;
constexpr double PALETA_ALTO   = 10;
constexpr double PALETA_Y      = 560;
constexpr double PALETA_VEL    = 650;

constexpr double PELOTA_RADIO  = 7;
constexpr double RAPIDEZ       = 400;
constexpr double ANGULO_MAX    = 1.0471975512;
constexpr double ESCALA_VECTOR = 0.12;

constexpr int VIDAS = 3;

constexpr int PUNTOS_POR_GOLPE  = 10;
constexpr int GOLPES_RESISTENTE = 3;

constexpr unsigned int COLOR_NORMAL     = 0xFFFFFF;
constexpr unsigned int COLOR_IRROMPIBLE = 0x5A5A5A;
constexpr unsigned int COLOR_RESISTENTE[GOLPES_RESISTENTE] = { 0xFFD2A8, 0xFF8A2A, 0xA8430A };

}

#endif
