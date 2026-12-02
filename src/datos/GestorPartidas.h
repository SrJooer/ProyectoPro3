#ifndef GESTORPARTIDAS_H
#define GESTORPARTIDAS_H

#include "Constantes.h"

#include <QString>

/** Todo lo necesario para retomar una partida: nivel, vidas, puntos, tiempo y el estado de cada bloque. */
struct PartidaGuardada {
    int nivel = 1;
    int vidas = Const::VIDAS_INICIALES;
    int puntos = 0;
    int segundosRestantes = 0;
    int segundosUsados = 0;
    int tipos[Const::FILAS][Const::COLUMNAS] = {};   // valores de TipoBloque
    int golpes[Const::FILAS][Const::COLUMNAS] = {};  // golpes que le quedan a cada bloque
};

/**
 * Guarda y carga partidas en un archivo BINARIO (QDataStream), uno por jugador.
 * Es un ejemplo de persistencia con datos de tamaño fijo: la matriz de bloques
 * se escribe celda por celda recorriendo filas y columnas.
 */
class GestorPartidas
{
public:
    static bool guardar(const QString &usuario, const PartidaGuardada &partida);
    static bool cargar(const QString &usuario, PartidaGuardada &partida);
    static bool existe(const QString &usuario);
    static void borrar(const QString &usuario);

private:
    static QString rutaArchivo(const QString &usuario);
};

#endif
