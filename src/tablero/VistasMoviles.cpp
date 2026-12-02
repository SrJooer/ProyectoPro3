#include "VistasMoviles.h"
#include "Constantes.h"
#include "Proyectil.h"
#include "Tema.h"

#include <QBrush>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QPen>

int VistaPelota::contador = 0;
int VistaProyectil::contador = 0;

// ---------------------------------------------------------------- VistaPelota

VistaPelota::VistaPelota(int id, QGraphicsScene *escenaJuego)
    : identificador(id)
    , escena(escenaJuego)
{
    const double radio = Const::PELOTA_RADIO;
    circulo = new QGraphicsEllipseItem(-radio, -radio, 2 * radio, 2 * radio);
    circulo->setBrush(QBrush(Tema::PELOTA));
    circulo->setPen(Qt::NoPen);
    circulo->setZValue(10);
    escena->addItem(circulo);

    lineaVector = new QGraphicsLineItem();
    QColor colorLinea = Tema::PELOTA;
    colorLinea.setAlpha(110);
    lineaVector->setPen(QPen(colorLinea, 1));
    lineaVector->setZValue(9);
    escena->addItem(lineaVector);

    ++contador;
}

VistaPelota::~VistaPelota()
{
    escena->removeItem(lineaVector);
    delete lineaVector;
    escena->removeItem(circulo);
    delete circulo;
    --contador;
}

void VistaPelota::colocar(double x, double y, double vx, double vy)
{
    circulo->setPos(x, y);
    lineaVector->setLine(x, y, x + vx * Const::ESCALA_VECTOR, y + vy * Const::ESCALA_VECTOR);
}

void VistaPelota::mostrarVector(bool visible)
{
    lineaVector->setVisible(visible);
}

// -------------------------------------------------------------- VistaProyectil

VistaProyectil::VistaProyectil(int id, QGraphicsScene *escenaJuego)
    : identificador(id)
    , escena(escenaJuego)
{
    rectangulo = new QGraphicsRectItem(-Proyectil::ANCHO / 2, -Proyectil::ALTO / 2,
                                       Proyectil::ANCHO, Proyectil::ALTO);
    rectangulo->setBrush(QBrush(Tema::LASER));
    rectangulo->setPen(Qt::NoPen);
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
