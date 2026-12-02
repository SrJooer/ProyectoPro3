#ifndef CONSTANTES_H
#define CONSTANTES_H

/**
 * Valores fijos del juego en un solo lugar. Si quieres cambiar la dificultad,
 * el tamaño del tablero o la duración de los efectos, se hace aquí.
 * Las unidades de velocidad son píxeles por segundo; los tiempos, segundos.
 */
namespace Const {

// ---- Ventana y zonas -------------------------------------------------------
constexpr int ANCHO = 800;
constexpr int ALTO = 600;
constexpr int ZONA_HUD = 48;      // franja superior con vidas, nivel, tiempo y puntos

// ---- Matriz de bloques -----------------------------------------------------
constexpr int FILAS = 8;
constexpr int COLUMNAS = 10;
constexpr double BLOQUE_ANCHO = 70;
constexpr double BLOQUE_ALTO = 24;
constexpr double BLOQUE_SEP = 4;
constexpr double GRILLA_X = 32;
constexpr double GRILLA_Y = 72;

// ---- Paleta ----------------------------------------------------------------
constexpr double PALETA_ANCHO = 110;
constexpr double PALETA_ALTO = 10;
constexpr double PALETA_Y = 560;
constexpr double PALETA_VEL = 650;
constexpr double PALETA_ANCHO_MIN = 56;
constexpr double PALETA_ANCHO_MAX = 240;

// ---- Pelota y física -------------------------------------------------------
constexpr double PELOTA_RADIO = 7;
constexpr double ANGULO_MAX = 1.0471975512;   // 60 grados, desviación máxima en la paleta
constexpr double ESCALA_VECTOR = 0.12;        // longitud de la línea que dibuja el vector velocidad
constexpr int MAX_PELOTAS = 6;
constexpr int PASO_FISICA_MS = 8;             // el hilo de física avanza cada 8 ms
constexpr int PASOS_POR_ENVIO = 2;            // y avisa a la pantalla cada 2 pasos (~60 Hz)
constexpr double SUBPASO_MAXIMO = 0.004;      // evita que la pelota atraviese bloques

// ---- Partida ---------------------------------------------------------------
constexpr int VIDAS_INICIALES = 3;
constexpr int VIDAS_MAXIMAS = 5;
constexpr int PUNTOS_BLOQUE_SIMPLE = 10;
constexpr int PUNTOS_GOLPE_REFORZADO = 10;
constexpr int PUNTOS_ROMPER_REFORZADO = 25;
constexpr int PUNTOS_POR_SEGUNDO_SOBRANTE = 5;

// ---- Power-ups y láser -----------------------------------------------------
constexpr double PROBABILIDAD_POWERUP = 0.22;  // por bloque destruible, al construir el nivel
constexpr double POWERUP_VEL_CAIDA = 150;
constexpr double POWERUP_ANCHO = 38;
constexpr double POWERUP_ALTO = 18;
constexpr double DURACION_EFECTO = 12;
constexpr double FACTOR_ALARGAR = 1.5;
constexpr double FACTOR_REDUCIR = 0.65;
constexpr double FACTOR_VELOCIDAD = 1.3;
constexpr int    MULTIPLICADOR_PUNTOS = 2;
constexpr int    PELOTAS_POR_POWERUP = 2;
constexpr double LASER_VELOCIDAD = 640;
constexpr double LASER_ENFRIAMIENTO = 0.35;

}

#endif
