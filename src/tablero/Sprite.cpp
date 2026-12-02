#include "Sprite.h"
#include "GestorImagenes.h"

#include <QPainter>

#include <algorithm>

Sprite::Sprite(const QRectF &areaInicial, Forma formaInicial, const QColor &relleno, QGraphicsItem *padre)
    : QGraphicsItem(padre)
    , area(areaInicial)
    , forma(formaInicial)
    , colorRelleno(relleno)
    , radioEsquinas(std::min(6.0, areaInicial.height() / 2.0))
{
}

void Sprite::setRelleno(const QColor &color)
{
    colorRelleno = color;
    update();
}

void Sprite::setBorde(const QColor &color, double grosor)
{
    prepareGeometryChange();
    colorBorde = color;
    grosorBorde = grosor;
    update();
}

void Sprite::setRadioEsquinas(double radio)
{
    radioEsquinas = radio;
    update();
}

void Sprite::setArea(const QRectF &nuevaArea)
{
    prepareGeometryChange();
    area = nuevaArea;
    update();
}

bool Sprite::setImagen(const char *direccion)
{
    imagen = GestorImagenes::cargar(direccion);   // nula si no existe: se queda el aspecto por defecto
    update();
    return !imagen.isNull();
}

QRectF Sprite::boundingRect() const
{
    const double margen = grosorBorde / 2.0 + 1.0;
    return area.adjusted(-margen, -margen, margen, margen);
}

void Sprite::paint(QPainter *pintor, const QStyleOptionGraphicsItem *, QWidget *)
{
    if (!imagen.isNull()) {
        pintor->setRenderHint(QPainter::SmoothPixmapTransform);
        pintor->drawPixmap(area, imagen, QRectF(imagen.rect()));
        return;
    }
    dibujarPorDefecto(pintor);
}

/** Aspecto por defecto: forma de color con borde opcional y un brillo suave arriba. */
void Sprite::dibujarPorDefecto(QPainter *pintor) const
{
    pintor->setRenderHint(QPainter::Antialiasing);
    pintor->setBrush(colorRelleno);
    pintor->setPen(grosorBorde > 0 ? QPen(colorBorde, grosorBorde) : QPen(Qt::NoPen));

    const QColor brillo(255, 255, 255, 80);
    switch (forma) {
    case Forma::Rectangulo:
        pintor->drawRect(area);
        break;
    case Forma::Redondeado: {
        pintor->drawRoundedRect(area, radioEsquinas, radioEsquinas);
        const double alto = std::max(2.0, area.height() * 0.28);
        pintor->setPen(Qt::NoPen);
        pintor->setBrush(brillo);
        pintor->drawRoundedRect(QRectF(area.left() + 4, area.top() + 2, area.width() - 8, alto), alto / 2, alto / 2);
        break;
    }
    case Forma::Circulo: {
        pintor->drawEllipse(area);
        pintor->setPen(Qt::NoPen);
        pintor->setBrush(brillo);
        const double lado = area.width() * 0.32;
        pintor->drawEllipse(QRectF(area.left() + area.width() * 0.2, area.top() + area.height() * 0.16, lado, lado));
        break;
    }
    }
}
