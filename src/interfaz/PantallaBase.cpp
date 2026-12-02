#include "PantallaBase.h"
#include "Assets.h"
#include "Constantes.h"
#include "FondoVideo.h"
#include "GestorImagenes.h"
#include "Tema.h"

#include <QPainter>
#include <QTimer>

PantallaBase::PantallaBase(QWidget *parent)
    : QWidget(parent)
    , fondo(16, QSizeF(Const::ANCHO, Const::ALTO))
{
    animacion = new QTimer(this);
    connect(animacion, &QTimer::timeout, this, [this]() {
        fondo.avanzar(cronometro.restart() / 1000.0);
        update();
    });

    // Cada fotograma nuevo del video repinta la pantalla, pero solo si se está viendo.
    connect(&FondoVideo::instancia(), &FondoVideo::fotogramaNuevo, this, [this]() {
        if (isVisible())
            update();
    });
}

/** Con imagen de fondo: la cubre toda sin deformarla. Sin imagen: color liso y burbujas. */
void PantallaBase::paintEvent(QPaintEvent *)
{
    QPainter pintor(this);

    // 1) Video: cubre toda la pantalla y se le pone un tinte lavanda encima.
    const FondoVideo &video = FondoVideo::instancia();
    if (video.funciona() && !video.fotograma().isNull()) {
        Tema::dibujarCubriendo(&pintor, rect(), video.fotograma());
        pintor.fillRect(rect(), Tema::VELO_VIDEO);
        return;
    }

    // 2) Imagen estática, o 3) color liso con burbujas.
    const QPixmap imagen = GestorImagenes::cargar(Assets::FONDO_MENU);
    if (!imagen.isNull()) {
        Tema::dibujarCubriendo(&pintor, rect(), imagen);
        return;
    }
    pintor.fillRect(rect(), Tema::FONDO);
    // Las burbujas viven en "medidas de diseño": se dibujan escaladas para que tengan el
    // mismo tamaño relativo en cualquier pantalla.
    pintor.scale(Tema::escala(), Tema::escala());
    fondo.dibujar(&pintor);
}

void PantallaBase::resizeEvent(QResizeEvent *evento)
{
    QWidget::resizeEvent(evento);
    fondo.redimensionar(QSizeF(width() / Tema::escala(), height() / Tema::escala()));
}

/** La animación solo corre mientras se ve la pantalla y solo si no hay video ni imagen de fondo. */
void PantallaBase::showEvent(QShowEvent *evento)
{
    QWidget::showEvent(evento);
    if (FondoVideo::instancia().funciona()) {
        usandoVideo = true;
        FondoVideo::instancia().solicitar();
        return;
    }
    if (!GestorImagenes::existe(Assets::FONDO_MENU)) {
        cronometro.start();
        animacion->start(33);
    }
}

void PantallaBase::hideEvent(QHideEvent *evento)
{
    QWidget::hideEvent(evento);
    animacion->stop();
    if (usandoVideo) {
        usandoVideo = false;
        FondoVideo::instancia().liberar();
    }
}
