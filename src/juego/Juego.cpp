#include "Juego.h"
#include "Constantes.h"
#include "Hud.h"
#include "Partida.h"
#include "Tema.h"

#include <QBrush>
#include <QGraphicsScene>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPen>

Juego::Juego(GestorAudio *audio, QWidget *parent)
    : QGraphicsView(parent)
{
    escena = new QGraphicsScene(0, 0, Const::ANCHO, Const::ALTO, this);
    setScene(escena);
    setFixedSize(Const::ANCHO, Const::ALTO);
    setFrameShape(QFrame::NoFrame);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setRenderHint(QPainter::Antialiasing);
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
    setFocusPolicy(Qt::StrongFocus);
    setMouseTracking(true);
    viewport()->setMouseTracking(true);

    dibujarEscenario();
    hud = new Hud(escena, this);
    partida = new Partida(escena, hud, audio, this);

    connect(partida, &Partida::nivelCompletado, this, &Juego::nivelCompletado);
    connect(partida, &Partida::juegoCompletado, this, &Juego::juegoCompletado);
    connect(partida, &Partida::partidaPerdida, this, &Juego::partidaPerdida);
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

/** Fondo y las tres paredes del área de juego (izquierda, derecha y techo bajo el HUD). */
void Juego::dibujarEscenario()
{
    escena->setBackgroundBrush(QBrush(Tema::FONDO));
    const QPen pared(Tema::PARED, 2);
    escena->addLine(1, Const::ZONA_HUD, 1, Const::ALTO, pared);
    escena->addLine(Const::ANCHO - 1, Const::ZONA_HUD, Const::ANCHO - 1, Const::ALTO, pared);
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
    case Qt::Key_V:
        partida->alternarVectores();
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
