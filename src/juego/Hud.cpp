#include "Hud.h"
#include "Constantes.h"
#include "Tema.h"

#include <QBrush>
#include <QFont>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QPen>
#include <QTimer>

namespace {
constexpr int MARGEN = 14;
constexpr int DURACION_AVISO_MS = 1800;
}

Hud::Hud(QGraphicsScene *escenaJuego, QObject *parent)
    : QObject(parent)
    , escena(escenaJuego)
{
    franja = escena->addRect(0, 0, Const::ANCHO, Const::ZONA_HUD, QPen(Tema::PARED, 1), QBrush(QColor("#12142A")));
    franja->setZValue(50);

    textoVidas = crearTexto(14, Tema::EXITO, 51);
    textoNivel = crearTexto(14, Tema::ACENTO, 51);
    textoPuntos = crearTexto(14, Qt::white, 51);
    textoTiempo = crearTexto(12, Qt::white, 51);
    textoEfectos = crearTexto(12, Tema::ACENTO, 51);
    textoAviso = crearTexto(16, Tema::ACENTO, 60);
    textoAviso->hide();

    velo = escena->addRect(0, Const::ZONA_HUD, Const::ANCHO, Const::ALTO - Const::ZONA_HUD,
                           Qt::NoPen, QBrush(QColor(13, 13, 26, 215)));
    velo->setZValue(100);
    velo->hide();
    textoTitulo = crearTexto(30, Tema::ACENTO, 101);
    textoDetalle = crearTexto(16, Qt::white, 101);
    textoTitulo->hide();
    textoDetalle->hide();

    temporizadorAviso = new QTimer(this);
    temporizadorAviso->setSingleShot(true);
    connect(temporizadorAviso, &QTimer::timeout, this, &Hud::ocultarAviso);
}

Hud::~Hud()
{
    QGraphicsItem *elementos[] = {franja, textoVidas, textoNivel, textoPuntos, textoTiempo, textoEfectos,
                                  textoAviso, velo, textoTitulo, textoDetalle};
    for (QGraphicsItem *elemento : elementos) {
        escena->removeItem(elemento);
        delete elemento;
    }
}

QGraphicsSimpleTextItem *Hud::crearTexto(int pixeles, const QColor &color, double z)
{
    QFont fuente("Consolas");
    fuente.setPixelSize(pixeles);
    fuente.setBold(true);
    auto *texto = escena->addSimpleText("", fuente);
    texto->setBrush(QBrush(color));
    texto->setZValue(z);
    return texto;
}

void Hud::actualizar(int vidas, int nivel, const QString &nombreNivel,
                     int segundosRestantes, int puntos, int multiplicador)
{
    textoVidas->setText(QString("VIDAS %1").arg(vidas));
    textoVidas->setPos(MARGEN, 5);

    textoNivel->setText(QString("NIVEL %1 - %2").arg(nivel).arg(nombreNivel.toUpper()));
    textoNivel->setPos((Const::ANCHO - textoNivel->boundingRect().width()) / 2, 5);

    textoPuntos->setText(multiplicador > 1 ? QString("PUNTOS %1  x%2").arg(puntos).arg(multiplicador)
                                           : QString("PUNTOS %1").arg(puntos));
    textoPuntos->setPos(Const::ANCHO - MARGEN - textoPuntos->boundingRect().width(), 5);

    const int minutos = segundosRestantes / 60;
    const int segundos = segundosRestantes % 60;
    textoTiempo->setText(QString("TIEMPO %1:%2").arg(minutos, 2, 10, QChar('0')).arg(segundos, 2, 10, QChar('0')));
    // El cronómetro se pone rojo cuando quedan menos de 20 segundos.
    textoTiempo->setBrush(QBrush(segundosRestantes <= 20 ? Tema::ERROR_TEXTO : QColor(Qt::white)));
    textoTiempo->setPos(MARGEN, 27);
}

void Hud::mostrarEfectos(const QString &texto)
{
    textoEfectos->setText(texto);
    textoEfectos->setPos(Const::ANCHO - MARGEN - textoEfectos->boundingRect().width(), 27);
}

void Hud::mostrarAviso(const QString &texto, const QColor &color)
{
    textoAviso->setText(texto);
    textoAviso->setBrush(QBrush(color));
    textoAviso->setPos((Const::ANCHO - textoAviso->boundingRect().width()) / 2, Const::ZONA_HUD + 8);
    textoAviso->show();
    temporizadorAviso->start(DURACION_AVISO_MS);
}

void Hud::ocultarAviso()
{
    textoAviso->hide();
}

void Hud::mostrarMensaje(const QString &titulo, const QString &detalle)
{
    textoTitulo->setText(titulo);
    textoTitulo->setPos((Const::ANCHO - textoTitulo->boundingRect().width()) / 2, 190);
    textoDetalle->setText(detalle);
    // Cada línea del detalle se centra respecto al cartel completo.
    textoDetalle->setPos((Const::ANCHO - textoDetalle->boundingRect().width()) / 2, 250);
    velo->show();
    textoTitulo->show();
    textoDetalle->show();
}

void Hud::ocultarMensaje()
{
    velo->hide();
    textoTitulo->hide();
    textoDetalle->hide();
}
