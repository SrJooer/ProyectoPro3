#ifndef GESTORPUNTAJES_H
#define GESTORPUNTAJES_H

#include <QList>
#include <QString>
#include <QStringList>

/** Un resultado guardado: quién jugó, qué nivel, cuántos puntos y cuánto tardó. */
struct RegistroPuntaje {
    QString usuario;
    int nivel = 1;               // 1..3 = modo historia; 0 = modo libre
    int puntos = 0;
    int segundos = 0;
    bool completado = false;     // true = terminó el nivel; false = perdió
    QString fecha;
    int oleada = 0;              // solo modo libre: hasta qué oleada llegó
};

/** Lo mejor de un jugador, para la tabla del ranking. */
struct ResumenJugador {
    QString usuario;
    int mejorHistoria = 0;       // mejor puntaje del modo historia
    int nivelMaximo = 0;         // nivel más alto completado (0 = ninguno)
    int mejorLibre = 0;          // mejor puntaje del modo libre
    int oleadaMaxima = 0;        // oleada más alta del modo libre
    int partidas = 0;            // cuántos resultados tiene guardados
};

/**
 * Tabla de posiciones en un archivo de texto (puntajes.txt), una línea por partida:
 *     usuario|nivel|puntos|segundos|completado|fecha|oleada
 * (las líneas antiguas, sin oleada, se siguen leyendo).
 * Sirve para el ranking de jugadores y para los mejores tiempos de cada nivel.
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

    /** Un resumen por cada usuario de la lista, aunque todavía no haya jugado (todo en 0). */
    static QList<ResumenJugador> resumenDe(const QStringList &usuarios);

private:
    static QList<RegistroPuntaje> leerTodos();
};

#endif
