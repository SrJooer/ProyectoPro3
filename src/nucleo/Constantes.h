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
constexpr int FILAS = 8;                // filas del modo historia (y de las partidas guardadas)
constexpr int FILAS_MAX = 17;           // filas que caben entre el HUD y la paleta (modo libre)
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
constexpr int PUNTOS_ROMPER_METAL = 50;          // solo la bomba puede romper un bloque metálico

// ---- Power-ups y láser -----------------------------------------------------
constexpr double PROBABILIDAD_POWERUP = 0.35;  // por bloque destruible (simples incluidos), al construir el nivel
constexpr double POWERUP_VEL_CAIDA = 150;
constexpr double POWERUP_ANCHO = 38;
constexpr double POWERUP_ALTO = 18;
constexpr double DURACION_EFECTO = 12;
constexpr double DURACION_FUEGO = 8;            // pelota de fuego
constexpr double DURACION_CONGELAR = 8;         // bajada de bloques detenida (modo libre)
constexpr double ESCUDO_Y = 588;                // piso temporal debajo de la paleta
constexpr double FACTOR_ALARGAR = 1.5;
constexpr double FACTOR_REDUCIR = 0.65;
constexpr double FACTOR_VELOCIDAD = 1.3;
constexpr int    MULTIPLICADOR_PUNTOS = 2;
constexpr int    PELOTAS_POR_POWERUP = 2;
constexpr double LASER_VELOCIDAD = 640;
constexpr double LASER_ENFRIAMIENTO = 0.35;

// ---- Modo libre ------------------------------------------------------------
constexpr int    FILAS_MODO_LIBRE = FILAS_MAX;   // la última fila es la línea de peligro
constexpr int    FILAS_INICIALES_LIBRE = 5;      // filas con bloques al empezar
constexpr double INTERVALO_BAJADA_INICIAL = 12;  // segundos entre bajadas en la oleada 1
constexpr double INTERVALO_BAJADA_MINIMO = 5;
constexpr double REDUCCION_BAJADA_POR_OLEADA = 1;
constexpr int    BAJADAS_POR_OLEADA = 5;          // cada 5 filas nuevas sube la oleada
constexpr double RAPIDEZ_LIBRE_INICIAL = 400;
constexpr double RAPIDEZ_LIBRE_POR_OLEADA = 15;
constexpr double RAPIDEZ_LIBRE_MAXIMA = 600;
constexpr int    BLOQUES_POR_COMBO = 5;           // cada 5 bloques sin tocar la paleta sube el combo
constexpr int    COMBO_MAXIMO = 4;
constexpr int    PUNTOS_MURO_DESPEJADO = 250;     // por oleada, al dejar la matriz vacía

// ---- Modo caos (dentro del modo libre) -----------------------------------
constexpr int    UMBRAL_CAOS_INICIAL = 30;        // bloques que llenan el medidor la primera vez
constexpr int    INCREMENTO_UMBRAL_CAOS = 10;     // cada vez cuesta 10 bloques más
constexpr double DURACION_CAOS = 20;
constexpr int    OLEADA_CAOS_PERMANENTE = 8;      // desde aquí el caos ya no termina
constexpr double PROBABILIDAD_POWERUP_CAOS = 0.85;   // filas nuevas durante el caos
constexpr double PROBABILIDAD_PREMIO_EXTRA_CAOS = 0.5; // bloques sin premio que igual sueltan uno
constexpr double INTERVALO_LLUVIA_CAOS = 1.2;     // un power-up cae del cielo cada 1.2 s
constexpr double FACTOR_EFECTOS_CAOS = 0.6;       // los efectos duran menos en el caos

}

#endif
