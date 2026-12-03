#ifndef NIVELES_H
#define NIVELES_H

#include "Constantes.h"

/**
 * Datos de los 3 niveles del juego (el reto del PDF). Solo describe cada
 * nivel; quien lo construye es MatrizBloques y quien lo juega es Partida.
 *
 *   Nivel 1: muro estándar, bloques de 1 golpe, velocidad constante, power-ups básicos (solo buenos).
 *   Nivel 2: bloques reforzados (2-3 golpes) e indestructibles, más power-ups.
 *   Nivel 3: filas que se desplazan, multipelota y velocidad que aumenta con el tiempo.
 */
namespace Niveles {

constexpr int TOTAL = 3;
constexpr int NIVEL_MODO_LIBRE = 0;     // así se identifica el modo libre en el ranking
constexpr int MAX_VARIANTES = 2;

struct ConfiguracionNivel {
    const char *nombre;
    const char *descripcion;
    int tiempoLimite;                       // segundos para completar el nivel
    double rapidezInicial;                  // px/s al empezar
    double aceleracion;                     // px/s ganados cada segundo (0 = velocidad constante)
    double rapidezMaxima;
    unsigned powerUpsPermitidos;            // máscara de bits (ver TipoPowerUp.h)
    bool filasMoviles;
    double velocidadFila[Const::FILAS];     // px/s de cada fila; el signo es la dirección inicial
    int variantes;                          // cuántos diseños distintos tiene el nivel
    int disenos[MAX_VARIANTES][Const::FILAS][Const::COLUMNAS];
};

/** Configuración del nivel 1..TOTAL (si el número no es válido devuelve el nivel 1). */
const ConfiguracionNivel &configuracion(int numeroNivel);

}

#endif
