#include "VistasMoviles.h"
#include "Assets.h"
#include "Constantes.h"
#include "Proyectil.h"
#include "Sprite.h"
#include "Tema.h"

#include <QGraphicsScene>

int VistaPelota::contador = 0;
int VistaProyectil::contador = 0;

// ---------------------------------------------------------------- VistaPelota

VistaPelota::VistaPelota(int id, QGraphicsScene *escenaJuego)
    : identificador(id)
    , escena(escenaJuego)
{
    const double radio = Const::PELOTA_RADIO;
    circulo = new Sprite(QRectF(-radio, -radio, 2 * radio, 2 * radio), Sprite::Forma::Circulo, Tema::PELOTA);
    circulo->setBorde(Tema::PELOTA_BORDE, 2);
    circulo->setImagen(Assets::PELOTA);
    circulo->setZValue(10);

    // Aura de la pelota de fuego: un círculo más grande DETRÁS de la pelota (funciona con o sin imagen).
    const double radioAura = radio * 1.9;
    QColor fuego = Tema::PELOTA_FUEGO;
    fuego.setAlpha(170);
    aura = new Sprite(QRectF(-radioAura, -radioAura, 2 * radioAura, 2 * radioAura), Sprite::Forma::Circulo, fuego,
                      circulo);
    aura->setFlag(QGraphicsItem::ItemStacksBehindParent);
    aura->hide();

    escena->addItem(circulo);
    ++contador;
}

VistaPelota::~VistaPelota()
{
    escena->removeItem(circulo);
    delete circulo;
    --contador;
}

void VistaPelota::colocar(double x, double y)
{
    circulo->setPos(x, y);
}

void VistaPelota::setFuego(bool activo)
{
    aura->setVisible(activo);
}

// -------------------------------------------------------------- VistaProyectil

VistaProyectil::VistaProyectil(int id, QGraphicsScene *escenaJuego)
    : identificador(id)
    , escena(escenaJuego)
{
    rectangulo = new Sprite(QRectF(-Proyectil::ANCHO / 2, -Proyectil::ALTO / 2, Proyectil::ANCHO, Proyectil::ALTO),
                            Sprite::Forma::Redondeado, Tema::LASER);
    rectangulo->setRadioEsquinas(2);
    rectangulo->setImagen(Assets::LASER);
    rectangulo->setZValue(9);
    escena->addItem(rectangulo);
    ++contador;
}

VistaProyectil::~VistaProyectil()
{
    escena->removeItem(rectangulo);
    delete rectangulo;
    --contador;
}

void VistaProyectil::colocar(double x, double y)
{
    rectangulo->setPos(x, y);
}
