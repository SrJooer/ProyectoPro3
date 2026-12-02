#ifndef GESTORPUNTAJES_H
#define GESTORPUNTAJES_H

#include <QList>
#include <QString>

/** Un resultado guardado: quién jugó, qué nivel, cuántos puntos y cuánto tardó. */
struct RegistroPuntaje {
    QString usuario;
    int nivel = 1;
    int puntos = 0;
    int segundos = 0;
    bool completado = false;     // true = terminó el nivel; false = perdió
    QString fecha;
};

/**
 * Tabla de posiciones en un archivo de texto (puntajes.txt), una línea por partida:
 *     usuario|nivel|puntos|segundos|completado|fecha
 * Sirve para el ranking de puntajes y para los mejores tiempos de cada nivel.
 */
class GestorPuntajes
{
public:
    static void registrar(const RegistroPuntaje &registro);

    /** Los mejores puntajes de todos los jugadores, de mayor a menor. */
    static QList<RegistroPuntaje> mejoresPuntajes(int cantidad);
    /** Los niveles completados más rápido (menor tiempo primero). */
    static QList<RegistroPuntaje> mejoresTiempos(int nivel, int cantidad);

    /** Mejor puntaje o mejor tiempo de un jugador en un nivel (-1 si todavía no hay). */
    static int mejorPuntajeDe(const QString &usuario, int nivel);
    static int mejorTiempoDe(const QString &usuario, int nivel);

private:
    static QList<RegistroPuntaje> leerTodos();
};

#endif
