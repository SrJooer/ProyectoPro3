#include "Paleta.h"
#include "Constantes.h"
#include "Tema.h"

#include <QBrush>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QPen>

#include <algorithm>

Paleta::Paleta(QGraphicsScene *escenaJuego)
    : escena(escenaJuego)
    , ancho(Const::PALETA_ANCHO)
{
    item = new QGraphicsRectItem(0, 0, ancho, Const::PALETA_ALTO);
    item->setBrush(QBrush(Tema::PALETA));
    item->setPen(Qt::NoPen);
    item->setZValue(10);
    escena->addItem(item);
    centrarEn(Const::ANCHO / 2.0);
}

Paleta::~Paleta()
{
    escena->removeItem(item);
    delete item;
    item = nullptr;
}

void Paleta::mover(double dt)
{
    const double direccion = (moviendoDerecha ? 1.0 : 0.0) - (moviendoIzquierda ? 1.0 : 0.0);
    if (direccion != 0.0)
        centrarEn(centroX() + direccion * Const::PALETA_VEL * dt);
}

void Paleta::centrarEn(double centro)
{
    posicionX = std::clamp(centro - ancho / 2.0, 0.0, Const::ANCHO - ancho);
    item->setPos(posicionX, Const::PALETA_Y);
}

/** Cambia el ancho conservando el centro de la paleta. */
void Paleta::fijarAncho(double nuevoAncho)
{
    const double centro = centroX();
    ancho = std::clamp(nuevoAncho, Const::PALETA_ANCHO_MIN, Const::PALETA_ANCHO_MAX);
    item->setRect(0, 0, ancho, Const::PALETA_ALTO);
    centrarEn(centro);
}

QRectF Paleta::rect() const
{
    return QRectF(posicionX, Const::PALETA_Y, ancho, Const::PALETA_ALTO);
}

double Paleta::arriba() const
{
    return Const::PALETA_Y;
}
