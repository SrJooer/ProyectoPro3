#include "Bloque.h"
#include "Constantes.h"

#include <QGraphicsRectItem>
#include <QBrush>
#include <QColor>

Bloque::Bloque()
    : tipo(VACIO), golpes(0), item(nullptr)
{
}

void Bloque::configurar(TipoBloque nuevoTipo)
{
    tipo = nuevoTipo;
    if (tipo == RESISTENTE)
        golpes = Const::GOLPES_RESISTENTE;
    else
        golpes = (tipo == NORMAL) ? 1 : 0;
}

bool Bloque::golpear()
{
    if (!rompible()) return false;
    --golpes;
    return golpes <= 0;
}

void Bloque::pintar()
{
    if (!item || tipo == VACIO) return;

    unsigned int color = Const::COLOR_NORMAL;
    if (tipo == RESISTENTE)
        color = Const::COLOR_RESISTENTE[golpes - 1];
    else if (tipo == IRROMPIBLE)
        color = Const::COLOR_IRROMPIBLE;

    item->setBrush(QBrush(QColor::fromRgb(color)));
}
