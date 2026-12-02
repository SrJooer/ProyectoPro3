#include "FondoDecorativo.h"

#include <QPainter>
#include <QRandomGenerator>

#include <algorithm>
#include <cmath>

namespace {

const QColor COLORES[] = {QColor("#FBC4DA"), QColor("#FFE38A"), QColor("#B8F0C8"), QColor("#B5E6FA"), QColor("#FFFFFF")};

double azar(double minimo, double maximo)
{
    return minimo + QRandomGenerator::global()->generateDouble() * (maximo - minimo);
}

}

FondoDecorativo::FondoDecorativo(int cantidad, const QSizeF &tamano, int opacidad)
    : cantidadBurbujas(std::min(cantidad, MAXIMO))
    , area(tamano)
{
    for (int i = 0; i < cantidadBurbujas; ++i) {
        reiniciar(burbujas[i], false);
        burbujas[i].color = COLORES[i % (sizeof(COLORES) / sizeof(COLORES[0]))];
        burbujas[i].color.setAlpha(opacidad);
    }
}

/** Coloca una burbuja con tamaño, velocidad y posición al azar (abajo del todo si desdeAbajo es true). */
void FondoDecorativo::reiniciar(Burbuja &burbuja, bool desdeAbajo)
{
    burbuja.radio = azar(8, 34);
    burbuja.velocidad = azar(12, 38);
    burbuja.fase = azar(0, 6.28);
    burbuja.x = azar(0, area.width());
    burbuja.y = desdeAbajo ? area.height() + burbuja.radio : azar(0, area.height());
}

/** Cambia el área (al cambiar el tamaño de la ventana) y reparte las burbujas en ella. */
void FondoDecorativo::redimensionar(const QSizeF &tamano)
{
    if (tamano == area || tamano.isEmpty())
        return;
    area = tamano;
    for (int i = 0; i < cantidadBurbujas; ++i)
        reiniciar(burbujas[i], false);
}

void FondoDecorativo::avanzar(double dt)
{
    tiempo += dt;
    for (int i = 0; i < cantidadBurbujas; ++i) {
        Burbuja &burbuja = burbujas[i];
        burbuja.y -= burbuja.velocidad * dt;
        if (burbuja.y + burbuja.radio < 0)
            reiniciar(burbuja, true);
    }
}

void FondoDecorativo::dibujar(QPainter *pintor) const
{
    pintor->setRenderHint(QPainter::Antialiasing);
    pintor->setPen(Qt::NoPen);
    for (int i = 0; i < cantidadBurbujas; ++i) {
        const Burbuja &burbuja = burbujas[i];
        const double balanceo = std::sin(tiempo * 0.8 + burbuja.fase) * 10;
        pintor->setBrush(burbuja.color);
        pintor->drawEllipse(QPointF(burbuja.x + balanceo, burbuja.y), burbuja.radio, burbuja.radio);
    }
}
