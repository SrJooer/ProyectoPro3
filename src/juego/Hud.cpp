#include "Hud.h"
#include "Constantes.h"
#include "Tema.h"

#include <QBrush>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QPen>
#include <QTimer>

#include <algorithm>
#include <cmath>
#include <initializer_list>

namespace {
constexpr int MARGEN = 14;
constexpr int DURACION_AVISO_MS = 1800;

// Medidor de caos en la segunda línea de la franja, al centro.
constexpr double BARRA_X = 270;
constexpr double BARRA_Y = 28;
constexpr double BARRA_ANCHO = 170;
constexpr double BARRA_ALTO = 15;

QString formatoTiempo(int segundos)
{
    return QString("%1:%2").arg(segundos / 60, 2, 10, QChar('0')).arg(segundos % 60, 2, 10, QChar('0'));
}
}

Hud::Hud(QGraphicsScene *escenaJuego, QObject *parent)
    : QObject(parent)
    , escena(escenaJuego)
{
    franja = escena->addRect(0, 0, Const::ANCHO, Const::ZONA_HUD, QPen(Tema::PARED, 3), QBrush(Tema::FRANJA_HUD));
    franja->setZValue(50);

    textoVidas = crearTexto(17, Tema::ROSA_CLARO, 51);
    textoNivel = crearTexto(16, Tema::ACENTO, 51);
    textoPuntos = crearTexto(17, Qt::white, 51);
    textoTiempo = crearTexto(14, Qt::white, 51);
    textoEfectos = crearTexto(13, Tema::ACENTO, 51);
    textoAviso = crearTexto(19, Tema::ACENTO, 60);
    textoAviso->hide();

    velo = escena->addRect(0, Const::ZONA_HUD, Const::ANCHO, Const::ALTO - Const::ZONA_HUD,
                           Qt::NoPen, QBrush(Tema::VELO));
    velo->setZValue(100);
    velo->hide();
    textoTitulo = crearTexto(38, Tema::ACENTO, 101);
    textoDetalle = crearTexto(18, Qt::white, 101);
    textoTitulo->hide();
    textoDetalle->hide();

    temporizadorAviso = new QTimer(this);
    temporizadorAviso->setSingleShot(true);
    connect(temporizadorAviso, &QTimer::timeout, this, &Hud::ocultarAviso);

    // ---- Modo libre (ocultos hasta que se juegue ese modo) ----
    textoCombo = crearTexto(14, Tema::ACENTO, 51);
    barraCaos = escena->addRect(BARRA_X, BARRA_Y, BARRA_ANCHO, BARRA_ALTO, QPen(Tema::BORDE, 1.5), QBrush(Tema::PANEL));
    barraCaos->setZValue(51);
    rellenoCaos = escena->addRect(BARRA_X, BARRA_Y, 0, BARRA_ALTO, Qt::NoPen, QBrush(Tema::CAOS));
    rellenoCaos->setZValue(52);
    textoCaos = crearTexto(11, Qt::white, 53);
    textoBajada = crearTexto(13, Qt::white, 51);
    configurarModoLibre(false);
}

Hud::~Hud()
{
    QGraphicsItem *elementos[] = {franja, textoVidas, textoNivel, textoPuntos, textoTiempo, textoEfectos,
                                  textoAviso, velo, textoTitulo, textoDetalle,
                                  textoCombo, barraCaos, rellenoCaos, textoCaos, textoBajada};
    for (QGraphicsItem *elemento : elementos) {
        escena->removeItem(elemento);
        delete elemento;
    }
}

QGraphicsSimpleTextItem *Hud::crearTexto(int pixeles, const QColor &color, double z)
{
    auto *texto = escena->addSimpleText("", Tema::fuenteJuego(pixeles));
    texto->setBrush(QBrush(color));
    texto->setZValue(z);
    return texto;
}

void Hud::actualizar(int vidas, int nivel, const QString &nombreNivel,
                     int segundosRestantes, int puntos, int multiplicador)
{
    // Las vidas se muestran como corazones.
    textoVidas->setText(QString("♥ ").repeated(vidas).trimmed());
    textoVidas->setPos(MARGEN, 2);

    textoNivel->setText(QString("Nivel %1 - %2").arg(nivel).arg(nombreNivel));
    textoNivel->setPos((Const::ANCHO - textoNivel->boundingRect().width()) / 2, 2);

    textoPuntos->setText(multiplicador > 1 ? QString("Puntos %1  x%2").arg(puntos).arg(multiplicador)
                                           : QString("Puntos %1").arg(puntos));
    textoPuntos->setPos(Const::ANCHO - MARGEN - textoPuntos->boundingRect().width(), 2);

    const int minutos = segundosRestantes / 60;
    const int segundos = segundosRestantes % 60;
    textoTiempo->setText(QString("Tiempo %1:%2").arg(minutos, 2, 10, QChar('0')).arg(segundos, 2, 10, QChar('0')));
    // El cronómetro se pone rosa cuando quedan menos de 20 segundos.
    textoTiempo->setBrush(QBrush(segundosRestantes <= 20 ? Tema::ROSA_CLARO : QColor(Qt::white)));
    textoTiempo->setPos(MARGEN, 25);
}

// =============================================================================
// Modo libre
// =============================================================================

void Hud::configurarModoLibre(bool activo)
{
    for (QGraphicsItem *elemento : std::initializer_list<QGraphicsItem *>{textoCombo, barraCaos, rellenoCaos,
                                                                        textoCaos, textoBajada})
        elemento->setVisible(activo);
    ultimoLlenado = -1;
    ultimaBajada = -1;
    ultimoEstadoCaos = -1;
}

void Hud::actualizarLibre(int vidas, int oleada, int segundosJugados, int puntos, int multiplicador, int combo)
{
    textoVidas->setText(QString("♥ ").repeated(vidas).trimmed());
    textoVidas->setPos(MARGEN, 2);

    textoNivel->setText(QString("MODO LIBRE - Oleada %1").arg(oleada));
    textoNivel->setPos((Const::ANCHO - textoNivel->boundingRect().width()) / 2, 2);

    textoPuntos->setText(multiplicador > 1 ? QString("Puntos %1  x%2").arg(puntos).arg(multiplicador)
                                           : QString("Puntos %1").arg(puntos));
    textoPuntos->setPos(Const::ANCHO - MARGEN - textoPuntos->boundingRect().width(), 2);

    // En el modo libre el tiempo cuenta hacia ADELANTE: es cuánto lleva sobreviviendo.
    textoTiempo->setText(QString("Tiempo %1").arg(formatoTiempo(segundosJugados)));
    textoTiempo->setBrush(QBrush(Qt::white));
    textoTiempo->setPos(MARGEN, 25);

    textoCombo->setText(combo > 1 ? QString("COMBO x%1").arg(combo) : QString());
    textoCombo->setPos(MARGEN + textoTiempo->boundingRect().width() + 14, 25);
}

void Hud::mostrarCaos(double llenado, bool enCaos, bool permanente, int segundosParaBajar, bool congelado)
{
    llenado = std::clamp(llenado, 0.0, 1.0);
    const int estado = permanente ? 2 : (enCaos ? 1 : 0);
    if (std::fabs(llenado - ultimoLlenado) >= 0.005 || estado != ultimoEstadoCaos) {
        ultimoLlenado = llenado;
        ultimoEstadoCaos = estado;
        rellenoCaos->setRect(BARRA_X, BARRA_Y, BARRA_ANCHO * llenado, BARRA_ALTO);
        rellenoCaos->setBrush(QBrush(enCaos ? Tema::ACENTO : Tema::CAOS));
        textoCaos->setText(permanente ? "¡CAOS TOTAL!" : (enCaos ? "¡MODO CAOS!" : "CAOS"));
        textoCaos->setBrush(QBrush(enCaos ? Tema::CONTORNO : QColor(Qt::white)));
        textoCaos->setPos(BARRA_X + (BARRA_ANCHO - textoCaos->boundingRect().width()) / 2,
                          BARRA_Y + (BARRA_ALTO - textoCaos->boundingRect().height()) / 2);
    }

    const int bajada = congelado ? -2 : std::max(0, segundosParaBajar);
    if (bajada != ultimaBajada) {
        ultimaBajada = bajada;
        textoBajada->setText(congelado ? QString("↓ hielo") : QString("↓ %1s").arg(bajada));
        textoBajada->setBrush(QBrush(congelado ? Tema::POWERUP_HIELO
                                               : (bajada <= 2 ? Tema::ROSA_CLARO : QColor(Qt::white))));
        textoBajada->setPos(BARRA_X + BARRA_ANCHO + 10, 25);
    }
}

void Hud::mostrarEfectos(const QString &texto)
{
    textoEfectos->setText(texto);
    textoEfectos->setPos(Const::ANCHO - MARGEN - textoEfectos->boundingRect().width(), 26);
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
    textoTitulo->setPos((Const::ANCHO - textoTitulo->boundingRect().width()) / 2, 170);
    textoDetalle->setText(detalle);
    textoDetalle->setPos((Const::ANCHO - textoDetalle->boundingRect().width()) / 2, 245);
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
