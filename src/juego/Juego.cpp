#include "Juego.h"
#include "Assets.h"
#include "Constantes.h"
#include "GestorImagenes.h"
#include "Hud.h"
#include "MenuEnPartida.h"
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
#include <QTransform>

#include <algorithm>

Juego::Juego(GestorAudio *audio, QWidget *parent)
    : QGraphicsView(parent)
    , burbujas(14, QSizeF(Const::ANCHO, Const::ALTO), 45)
{
    escena = new QGraphicsScene(0, 0, Const::ANCHO, Const::ALTO, this);
    setScene(escena);
    setFrameShape(QFrame::NoFrame);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setRenderHint(QPainter::Antialiasing);
    setRenderHint(QPainter::SmoothPixmapTransform);
    setAlignment(Qt::AlignCenter);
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
    connect(partida, &Partida::modoLibreTerminado, this, &Juego::modoLibreTerminado);

    // Menú con botones, encima del área de juego (la franja del marcador queda visible).
    menuPartida = new MenuEnPartida(this);
    menuPartida->hide();
    areaVisible = escena->sceneRect();

    connect(partida, &Partida::menuSolicitado, this,
            [this](Partida::Estado estado, const QString &titulo, const QString &detalle) {
                MenuEnPartida::Modo modo = MenuEnPartida::Modo::Pausa;
                switch (estado) {
                case Partida::Estado::NivelCompletado: modo = MenuEnPartida::Modo::NivelCompletado; break;
                case Partida::Estado::Derrota:         modo = MenuEnPartida::Modo::Derrota; break;
                case Partida::Estado::Victoria:        modo = MenuEnPartida::Modo::Victoria; break;
                default: break;
                }
                menuPartida->configurarModoLibre(partida->esModoLibre());
                menuPartida->mostrar(modo, titulo, detalle);
            });
    connect(partida, &Partida::menuOcultado, menuPartida, &QWidget::hide);

    connect(menuPartida, &MenuEnPartida::continuarPresionado, this, [this]() { partida->alternarPausa(); });
    connect(menuPartida, &MenuEnPartida::reiniciarPresionado, this, [this]() { partida->reiniciarNivel(); });
    connect(menuPartida, &MenuEnPartida::guardarPresionado, this,
            [this]() { emit guardarPartidaSolicitado(partida->capturarEstado()); });
    connect(menuPartida, &MenuEnPartida::siguientePresionado, this, [this]() { partida->accionPrincipal(); });
    connect(menuPartida, &MenuEnPartida::menuPresionado, this, [this]() {
        if (puedeSalirAlMenu()) {
            partida->abandonar();       // modo libre: el puntaje de la partida que se deja va al ranking
            partida->detener();
            emit volverAlMenu();
        }
    });

    // El fondo de burbujas se anima solo mientras el juego es visible y solo si NO hay imagen de fondo
    // (con imagen no hay nada que animar: así no se repinta toda la pantalla 30 veces por segundo).
    animacionFondo = new QTimer(this);
    connect(animacionFondo, &QTimer::timeout, this, [this]() {
        if (GestorImagenes::existe(fondoDelNivel()))
            return;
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

/**
 * Escala la vista para que la escena de 800x600 llene la ventana sin deformarse.
 * La lógica sigue trabajando en coordenadas de 800x600: solo cambia cómo se ve.
 */
void Juego::ajustarAVentana()
{
    const QSize tamano = viewport()->size();
    if (tamano.isEmpty())
        return;
    const double factor = std::min(tamano.width() / double(Const::ANCHO), tamano.height() / double(Const::ALTO));
    setTransform(QTransform::fromScale(factor, factor));

    // Lo que se ve de la escena, incluidas las franjas a los lados (o arriba y abajo).
    areaVisible = mapToScene(viewport()->rect()).boundingRect();
    burbujas.redimensionar(areaVisible.size());

    // El menú en partida cubre todo menos la franja del marcador.
    const int arribaMenu = mapFromScene(QPointF(0, Const::ZONA_HUD)).y();
    menuPartida->setGeometry(0, arribaMenu, width(), height() - arribaMenu);
}

void Juego::resizeEvent(QResizeEvent *evento)
{
    QGraphicsView::resizeEvent(evento);
    ajustarAVentana();
}

/**
 * La imagen de fondo ya recortada y escalada al tamaño real de la ventana. Se calcula UNA vez
 * (y de nuevo solo si cambia la ventana o el nivel): así cada cuadro solo copia la imagen,
 * en vez de reescalar una imagen grande 60 veces por segundo.
 */
const QPixmap &Juego::fondoParaVentana(const char *ruta)
{
    const qreal razon = devicePixelRatioF();
    const QSize destino = (QSizeF(viewport()->size()) * razon).toSize();
    if (rutaEnCache != QString::fromUtf8(ruta) || tamanoEnCache != destino) {
        rutaEnCache = QString::fromUtf8(ruta);
        tamanoEnCache = destino;
        fondoEnCache = QPixmap(destino);
        fondoEnCache.setDevicePixelRatio(razon);
        fondoEnCache.fill(Tema::FONDO);
        QPainter pintor(&fondoEnCache);
        Tema::dibujarCubriendo(&pintor, QRectF(QPointF(0, 0), QSizeF(destino) / razon), GestorImagenes::cargar(ruta));
    }
    return fondoEnCache;
}

/**
 * El fondo cubre TODA la ventana (no solo los 800x600 del juego). Fuera del área de juego
 * se oscurece un poco para que se note dónde rebota la pelota.
 */
void Juego::drawBackground(QPainter *pintor, const QRectF &)
{
    const QRectF juego = sceneRect();
    const char *rutaFondo = fondoDelNivel();
    if (GestorImagenes::existe(rutaFondo)) {
        // Se dibuja en coordenadas de la ventana (sin la escala de la escena): la imagen ya viene
        // escalada y recortada a ese tamaño, así que solo se copia.
        pintor->save();
        pintor->resetTransform();
        pintor->drawPixmap(0, 0, fondoParaVentana(rutaFondo));
        pintor->restore();
    } else {
        pintor->fillRect(areaVisible, Tema::FONDO);
        pintor->save();
        pintor->translate(areaVisible.topLeft());
        burbujas.dibujar(pintor);
        pintor->restore();
    }

    QColor sombra = Tema::CONTORNO;
    sombra.setAlpha(110);
    const QRectF franjas[] = {
        QRectF(QPointF(areaVisible.left(), areaVisible.top()), QPointF(juego.left(), areaVisible.bottom())),
        QRectF(QPointF(juego.right(), areaVisible.top()), QPointF(areaVisible.right(), areaVisible.bottom())),
        QRectF(QPointF(juego.left(), areaVisible.top()), QPointF(juego.right(), juego.top())),
        QRectF(QPointF(juego.left(), juego.bottom()), QPointF(juego.right(), areaVisible.bottom())),
    };
    for (const QRectF &franja : franjas) {
        if (franja.width() > 0 && franja.height() > 0)
            pintor->fillRect(franja, sombra);
    }
}

void Juego::showEvent(QShowEvent *evento)
{
    QGraphicsView::showEvent(evento);
    ajustarAVentana();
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

void Juego::iniciarModoLibre()
{
    partida->iniciarModoLibre();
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
        if (estado == Partida::Estado::Pausa && !partida->esModoLibre())
            emit guardarPartidaSolicitado(partida->capturarEstado());
        break;
    case Qt::Key_M:
        if (puedeSalirAlMenu()) {
            partida->abandonar();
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
