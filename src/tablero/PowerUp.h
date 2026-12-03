#ifndef POWERUP_H
#define POWERUP_H

#include "TipoPowerUp.h"

#include <QColor>
#include <QRectF>
#include <QString>

class Sprite;
class QGraphicsScene;
class QGraphicsSimpleTextItem;

/**
 * Lo que un power-up necesita pedirle a la partida cuando la paleta lo atrapa.
 * Es una interfaz (clase abstracta): los power-ups no conocen la clase Partida,
 * solo este contrato, así que se pueden probar y cambiar de forma independiente.
 */
class ReceptorPowerUps
{
public:
    virtual ~ReceptorPowerUps() = default;
    virtual void activarEfectoTemporal(TipoPowerUp tipo) = 0;
    virtual void agregarPelotasExtra(int cantidad) = 0;
    virtual void sumarVida() = 0;
    virtual void armarBomba() = 0;          // la bomba no dura un tiempo: espera al próximo bloque
};

/**
 * Power-up que cae desde un bloque destruido. Clase base ABSTRACTA con
 * herencia simple: cada tipo concreto (PowerUp.cpp) hereda de aquí y
 * sobrescribe aplicar(), etiqueta(), color() y aviso().
 *
 * Es un objeto del hilo principal: cae con el temporizador de la partida
 * (no con el hilo de física) y se destruye con delete al atraparlo o perderlo.
 */
class PowerUp
{
public:
    virtual ~PowerUp();

    PowerUp(const PowerUp &) = delete;
    PowerUp &operator=(const PowerUp &) = delete;

    /** Fábrica: crea el power-up concreto que corresponde al tipo y lo dibuja en la escena. */
    static PowerUp *crear(TipoPowerUp tipo, double centroX, double centroY, QGraphicsScene *escena);

    void caer(double dt);
    QRectF rect() const;
    bool salioDePantalla() const;
    TipoPowerUp tipo() const { return tipoPowerUp; }

    /** Efecto sobre la partida al ser atrapado (método polimórfico). */
    virtual void aplicar(ReceptorPowerUps &receptor) const = 0;
    virtual QString etiqueta() const = 0;   // texto corto dentro de la cápsula
    virtual QString aviso() const = 0;      // mensaje que ve el jugador al atraparlo
    virtual QColor color() const = 0;
    virtual bool esBeneficioso() const { return true; }

    /** Cuántos power-ups existen en memoria (debe ser 0 al cerrar). */
    static int vivos() { return contador; }

protected:
    PowerUp(TipoPowerUp tipo, double centroX, double centroY);

private:
    void crearGrafico(QGraphicsScene *escena);

    TipoPowerUp tipoPowerUp;
    double centroX;
    double centroY;
    QGraphicsScene *escena = nullptr;
    Sprite *capsula = nullptr;
    QGraphicsSimpleTextItem *texto = nullptr;

    static int contador;
};

#endif
