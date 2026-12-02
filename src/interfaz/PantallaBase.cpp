#include "PantallaBase.h"
#include "Assets.h"
#include "Constantes.h"
#include "GestorImagenes.h"
#include "Tema.h"

#include <QPainter>
#include <QTimer>

PantallaBase::PantallaBase(QWidget *parent)
    : QWidget(parent)
    , fondo(16, QSizeF(Const::ANCHO, Const::ALTO))
{
    setFixedSize(Const::ANCHO, Const::ALTO);

    animacion = new QTimer(this);
    connect(animacion, &QTimer::timeout, this, [this]() {
        fondo.avanzar(cronometro.restart() / 1000.0);
        update();
    });
}

/** Con imagen de fondo: se estira cubriendo toda la ventana. Sin imagen: color liso y burbujas. */
void PantallaBase::paintEvent(QPaintEvent *)
{
    QPainter pintor(this);
    const QPixmap imagen = GestorImagenes::cargar(Assets::FONDO_MENU);
    if (!imagen.isNull()) {
        pintor.setRenderHint(QPainter::SmoothPixmapTransform);
        pintor.drawPixmap(rect(), imagen, imagen.rect());
        return;
    }
    pintor.fillRect(rect(), Tema::FONDO);
    fondo.dibujar(&pintor);
}

/** La animación solo corre mientras se ve la pantalla y solo si no hay imagen de fondo. */
void PantallaBase::showEvent(QShowEvent *evento)
{
    QWidget::showEvent(evento);
    if (!GestorImagenes::existe(Assets::FONDO_MENU)) {
        cronometro.start();
        animacion->start(33);
    }
}

void PantallaBase::hideEvent(QHideEvent *evento)
{
    QWidget::hideEvent(evento);
    animacion->stop();
}
