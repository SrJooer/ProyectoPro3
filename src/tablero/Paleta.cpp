#include "Paleta.h"
#include "Assets.h"
#include "Constantes.h"
#include "Sprite.h"
#include "Tema.h"

#include <QGraphicsScene>

#include <algorithm>

Paleta::Paleta(QGraphicsScene *escenaJuego)
    : escena(escenaJuego)
    , ancho(Const::PALETA_ANCHO)
{
    item = new Sprite(QRectF(0, 0, ancho, Const::PALETA_ALTO), Sprite::Forma::Redondeado, Tema::PALETA);
    item->setRadioEsquinas(Const::PALETA_ALTO / 2);
    item->setBorde(Tema::PALETA_BORDE, 2);
    item->setImagen(Assets::PALETA);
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
    item->setArea(QRectF(0, 0, ancho, Const::PALETA_ALTO));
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
