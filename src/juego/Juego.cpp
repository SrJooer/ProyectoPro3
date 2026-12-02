#include "Juego.h"
#include "Assets.h"
#include "Constantes.h"
#include "GestorImagenes.h"
#include "Hud.h"
#include "Partida.h"
#include "Tema.h"

#include <QGraphicsLineItem>
#include <QGraphicsScene>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>
#include <QShowEvent>
#include <QTimer>

Juego::Juego(GestorAudio *audio, QWidget *parent)
    : QGraphicsView(parent)
    , burbujas(14, QSizeF(Const::ANCHO, Const::ALTO), 45)
{
    escena = new QGraphicsScene(0, 0, Const::ANCHO, Const::ALTO, this);
    setScene(escena);
    setFixedSize(Const::ANCHO, Const::ALTO);
    setFrameShape(QFrame::NoFrame);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    viewport()->setMouseTracking(true);

    dibujarParedes();
    hud = new Hud(escena, this);
    partida = new Partida(escena, hud, audio, this);

    connect(partida, &Partida::nivelCompletado, this, &Juego::nivelCompletado);
    connect(partida, &Partida::juegoCompletado, this, &Juego::juegoCompletado);
    connect(partida, &Partida::partidaPerdida, this, &Juego::partidaPerdida);

    // El fondo de burbujas se anima solo mientras el juego es visible.
    animacionFondo = new QTimer(this);
    connect(animacionFondo, &QTimer::timeout, this, [this]() {
        burbujas.avanzar(cronometroFondo.restart() / 1000.0);
        viewport()->update();
    });
}

Juego::~Juego()
{
    // Orden de borrado: primero la partida (detiene el hilo y borra sus objetos gráficos),
    // luego el HUD y al final la escena. Se hace explícito para no depender del orden de Qt.
    delete partida;
    partida = nullptr;
    delete hud;
    hud = nullptr;
    setScene(nullptr);
    delete escena;
    escena = nullptr;
}

/** Paredes laterales del área de juego (el techo es la franja del marcador). */
void Juego::dibujarParedes()
{
    const QPen pared(Tema::PARED, 4);
    escena->addLine(2, Const::ZONA_HUD, 2, Const::ALTO, pared)->setZValue(5);
    escena->addLine(Const::ANCHO - 2, Const::ZONA_HUD, Const::ANCHO - 2, Const::ALTO, pared)->setZValue(5);
}

/** Imagen de fondo del nivel actual: la propia del nivel, o la general del juego. */
const char *Juego::fondoDelNivel() const
{
    const int indice = partida ? partida->nivel() - 1 : -1;
    if (indice >= 0 && indice < 3 && GestorImagenes::existe(Assets::FONDO_NIVEL[indice]))
        return Assets::FONDO_NIVEL[indice];
    return Assets::FONDO_JUEGO;
}

/** Con imagen de fondo se dibuja esa imagen; si no, color liso con burbujas de colores. */
void Juego::drawBackground(QPainter *pintor, const QRectF &)
{
    const QRectF escenaCompleta = sceneRect();
    const QPixmap imagen = GestorImagenes::cargar(fondoDelNivel());
    if (!imagen.isNull()) {
        pintor->setRenderHint(QPainter::SmoothPixmapTransform);
        pintor->drawPixmap(escenaCompleta, imagen, QRectF(imagen.rect()));
        return;
    }
    pintor->fillRect(escenaCompleta, Tema::FONDO);
    burbujas.dibujar(pintor);
}

void Juego::showEvent(QShowEvent *evento)
{
    QGraphicsView::showEvent(evento);
    cronometroFondo.start();
    animacionFondo->start(33);
}

void Juego::hideEvent(QHideEvent *evento)
{
    QGraphicsView::hideEvent(evento);
    animacionFondo->stop();
}

void Juego::iniciarNivel(int numeroNivel)
{
    partida->iniciarNivel(numeroNivel, 0, Const::VIDAS_INICIALES);
    setFocus();
}

void Juego::continuarPartida(const PartidaGuardada &guardada)
{
    partida->continuarPartida(guardada);
    setFocus();
}

void Juego::detener()
{
    partida->detener();
}

bool Juego::puedeSalirAlMenu() const
{
    const Partida::Estado estado = partida->estado();
    return estado == Partida::Estado::Pausa || estado == Partida::Estado::NivelCompletado
           || estado == Partida::Estado::Derrota || estado == Partida::Estado::Victoria;
}

void Juego::keyPressEvent(QKeyEvent *evento)
{
    if (evento->isAutoRepeat())
        return;

    const Partida::Estado estado = partida->estado();
    switch (evento->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        partida->moverPaletaIzquierda(true);
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        partida->moverPaletaDerecha(true);
        break;
    case Qt::Key_Space:
        partida->accionPrincipal();
        break;
    case Qt::Key_Escape:
    case Qt::Key_P:
        partida->alternarPausa();
        break;
    case Qt::Key_R:
        if (estado == Partida::Estado::Pausa || estado == Partida::Estado::Derrota)
            partida->reiniciarNivel();
        break;
    case Qt::Key_G:
        if (estado == Partida::Estado::Pausa)
            emit guardarPartidaSolicitado(partida->capturarEstado());
        break;
    case Qt::Key_M:
        if (puedeSalirAlMenu()) {
            partida->detener();
            emit volverAlMenu();
        }
        break;
    default:
        QGraphicsView::keyPressEvent(evento);
    }
}

void Juego::keyReleaseEvent(QKeyEvent *evento)
{
    if (evento->isAutoRepeat())
        return;

    switch (evento->key()) {
    case Qt::Key_Left:
    case Qt::Key_A:
        partida->moverPaletaIzquierda(false);
        break;
    case Qt::Key_Right:
    case Qt::Key_D:
        partida->moverPaletaDerecha(false);
        break;
    default:
        QGraphicsView::keyReleaseEvent(evento);
    }
}

void Juego::mouseMoveEvent(QMouseEvent *evento)
{
    partida->seguirRaton(mapToScene(evento->position().toPoint()).x());
}

void Juego::mousePressEvent(QMouseEvent *evento)
{
    if (evento->button() == Qt::LeftButton)
        partida->accionPrincipal();
}
