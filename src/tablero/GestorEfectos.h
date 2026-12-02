#ifndef GESTOREFECTOS_H
#define GESTOREFECTOS_H

#include "Pila.h"
#include "TipoPowerUp.h"

#include <QString>

/** Un efecto temporal en marcha: qué power-up es y cuántos segundos le quedan. */
struct EfectoTemporal {
    TipoPowerUp tipo;
    double segundosRestantes;
};

/**
 * Administra los efectos temporales de los power-ups (paleta larga/corta,
 * láser, puntos x2 y velocidad extra) usando una PILA hecha a mano.
 *
 * El efecto activado más recientemente está en la cima. Al perder una vida o
 * cambiar de nivel, los efectos se deshacen sacándolos de la pila uno por uno
 * (el último en activarse es el primero en deshacerse: orden LIFO).
 *
 * La partida no pregunta "¿qué efectos hay?"; pregunta el resultado combinado
 * (por ejemplo factorAncho()), así que no importa en qué orden terminen.
 */
class GestorEfectos
{
public:
    GestorEfectos() = default;
    ~GestorEfectos();

    GestorEfectos(const GestorEfectos &) = delete;
    GestorEfectos &operator=(const GestorEfectos &) = delete;

    /** Activa un efecto. Si ya estaba activo solo reinicia su duración (no se acumulan). */
    void activar(TipoPowerUp tipo, double duracionSegundos);

    /** Descuenta tiempo y elimina los vencidos. Devuelve true si alguno terminó. */
    bool actualizar(double dt);

    /** Deshace todos los efectos desde la cima hasta el fondo. */
    void deshacerTodos();

    // Resultado combinado de los efectos activos.
    double factorAncho() const;
    double factorVelocidad() const;
    bool laserActivo() const;
    int multiplicadorPuntos() const;

    int cantidad() const { return efectosActivos.tamano(); }
    QString resumenParaHud() const;

private:
    bool estaActivo(TipoPowerUp tipo) const;

    Pila<EfectoTemporal *> efectosActivos;
};

#endif
