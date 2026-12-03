#include "Partida.h"
#include "Constantes.h"
#include "GestorAudio.h"
#include "Hud.h"
#include "MatrizBloques.h"
#include "MotorFisica.h"
#include "Paleta.h"
#include "Tema.h"
#include "VistasMoviles.h"

#include <QBrush>
#include <QCoreApplication>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QPen>
#include <QRandomGenerator>
#include <QThread>
#include <QTimer>

#include <algorithm>
#include <cmath>
#include <initializer_list>

namespace {
constexpr double ANGULO_LANZAMIENTO_MAX = 0.35;   // radianes (~20 grados) a cada lado de la vertical
}

// =============================================================================
// Construcción y destrucción
// =============================================================================

Partida::Partida(QGraphicsScene *escenaJuego, Hud *panel, GestorAudio *sonidos, QObject *parent)
    : QObject(parent)
    , escena(escenaJuego)
    , hud(panel)
    , audio(sonidos)
{
    paleta = new Paleta(escena);

    // El motor de física vive en su propio hilo. Se crea sin padre porque un objeto con padre no puede cambiar de hilo.
    motor = new MotorFisica;
    hiloFisica = new QThread(this);
    motor->moveToThread(hiloFisica);
    connect(hiloFisica, &QThread::started, motor, &MotorFisica::iniciar);
    connect(hiloFisica, &QThread::finished, motor, &QObject::deleteLater);

    // Señales del hilo de física -> slots del hilo principal (Qt las encola solo, por ser hilos distintos).
    connect(motor, &MotorFisica::pelotaMovida, this, &Partida::alMoverPelota);
    connect(motor, &MotorFisica::pelotaPerdida, this, &Partida::alPerderPelota);
    connect(motor, &MotorFisica::sinPelotas, this, &Partida::alQuedarseSinPelotas);
    connect(motor, &MotorFisica::proyectilMovido, this, &Partida::alMoverProyectil);
    connect(motor, &MotorFisica::proyectilEliminado, this, &Partida::alEliminarProyectil);
    connect(motor, &MotorFisica::bloqueGolpeado, this, &Partida::alGolpearBloque);
    connect(motor, &MotorFisica::bloqueDestruido, this, &Partida::alDestruirBloque);
    connect(motor, &MotorFisica::filaDesplazada, this, &Partida::alDesplazarFila);
    connect(motor, &MotorFisica::reboteSonoro, this, &Partida::alRebotar);
    connect(motor, &MotorFisica::nivelDespejado, this, &Partida::alDespejarNivel);
    connect(motor, &MotorFisica::bombaExplotada, this, &Partida::alExplotarBomba);
    hiloFisica->start();

    // Elementos del modo libre y de los power-ups nuevos (ocultos hasta que hagan falta).
    const double yPeligro = Const::GRILLA_Y + (Const::FILAS_MODO_LIBRE - 1) * (Const::BLOQUE_ALTO + Const::BLOQUE_SEP)
                            - Const::BLOQUE_SEP / 2;
    lineaPeligro = escena->addLine(4, yPeligro, Const::ANCHO - 4, yPeligro, QPen(Tema::LINEA_PELIGRO, 2, Qt::DashLine));
    lineaPeligro->setZValue(1);
    lineaPeligro->hide();
    lineaEscudo = escena->addLine(4, Const::ESCUDO_Y, Const::ANCHO - 4, Const::ESCUDO_Y,
                                  QPen(Tema::ESCUDO, 4, Qt::SolidLine, Qt::RoundCap));
    lineaEscudo->setZValue(7);
    lineaEscudo->hide();
    veloCaos = escena->addRect(0, Const::ZONA_HUD, Const::ANCHO, Const::ALTO - Const::ZONA_HUD, Qt::NoPen,
                               QBrush(Tema::CAOS));
    veloCaos->setZValue(-1);      // detrás de los bloques, encima del fondo
    veloCaos->hide();

    // Temporizador de la interfaz: mueve la paleta, los power-ups y el cronómetro (~60 veces por segundo).
    temporizador = new QTimer(this);
    temporizador->setTimerType(Qt::PreciseTimer);
    connect(temporizador, &QTimer::timeout, this, &Partida::actualizar);
    reloj.start();
    temporizador->start(16);
}

Partida::~Partida()
{
    temporizador->stop();
    limpiarNivel();

    // Cierre ordenado del hilo: primero que termine su bucle de eventos y luego esperarlo.
    hiloFisica->quit();
    hiloFisica->wait();

    delete paleta;
    paleta = nullptr;

    for (QGraphicsItem *elemento : std::initializer_list<QGraphicsItem *>{lineaPeligro, lineaEscudo, veloCaos}) {
        escena->removeItem(elemento);
        delete elemento;
    }
}

// =============================================================================
// Ciclo de vida de un nivel
// =============================================================================

/**
 * Libera TODO lo del nivel anterior en un orden seguro:
 *  1) Se ignoran las señales del motor (nivelActivo = false).
 *  2) Se le pide al hilo de física que borre sus pelotas y suelte la matriz (bloqueante).
 *  3) Se descartan las señales que ya estaban en camino.
 *  4) Se borran vistas, power-ups, efectos y por último la matriz.
 */
void Partida::limpiarNivel()
{
    emit menuOcultado();
    nivelActivo = false;
    motor->detenerYLimpiar();
    QCoreApplication::sendPostedEvents(this, QEvent::MetaCall);

    vaciarVistasYPowerUps();
    efectos.deshacerTodos();
    bombaLista = false;
    if (paleta)
        aplicarEfectos();               // paleta normal, sin escudo ni fuego
    if (veloCaos)
        veloCaos->hide();

    delete matriz;
    matriz = nullptr;
}

/** Ajusta lo que cambia entre el modo historia y el modo libre (HUD, línea de peligro...). */
void Partida::prepararModo(bool libreActivo)
{
    modoLibre = libreActivo;
    puntajeRegistrado = false;
    lineaPeligro->setVisible(libreActivo);
    veloCaos->hide();
    hud->configurarModoLibre(libreActivo);
    hudVidas = hudPuntos = hudSegundos = hudMultiplicador = hudNivel = hudOleada = hudCombo = -1;
}

/** Elige el diseño del nivel al azar, sin repetir el último que se jugó de ese nivel. */
int Partida::elegirVariante(const Niveles::ConfiguracionNivel &configuracion, int numeroNivel)
{
    int &ultima = ultimaVariante[numeroNivel - 1];
    if (configuracion.variantes <= 1) {
        ultima = 0;
        return 0;
    }
    int elegida = QRandomGenerator::global()->bounded(configuracion.variantes - (ultima >= 0 ? 1 : 0));
    if (ultima >= 0 && elegida >= ultima)
        ++elegida;
    ultima = elegida;
    return elegida;
}

void Partida::iniciarNivel(int numeroNivel, int puntosAcumulados, int vidasRestantes, int variante)
{
    limpiarNivel();
    prepararModo(false);

    nivelActual = std::clamp(numeroNivel, 1, Niveles::TOTAL);
    const Niveles::ConfiguracionNivel &configuracion = Niveles::configuracion(nivelActual);
    varianteActual = (variante >= 0) ? std::min(variante, configuracion.variantes - 1)
                                     : elegirVariante(configuracion, nivelActual);
    ultimaVariante[nivelActual - 1] = varianteActual;

    vidas = vidasRestantes;
    puntos = puntosAcumulados;
    puntosAlEmpezarNivel = puntosAcumulados;
    segundosRestantes = configuracion.tiempoLimite;
    segundosUsados = 0;
    segundosDeJuego = 0;
    rapidezActual = configuracion.rapidezInicial;

    matriz = new MatrizBloques(escena);
    matriz->construir(configuracion, varianteActual);

    hud->ocultarMensaje();
    reiniciarMotor();
    prepararPelotaPegada();
    aplicarEfectos();
    refrescarHud();
}

void Partida::continuarPartida(const PartidaGuardada &guardada)
{
    limpiarNivel();
    prepararModo(false);

    nivelActual = std::clamp(guardada.nivel, 1, Niveles::TOTAL);
    const Niveles::ConfiguracionNivel &configuracion = Niveles::configuracion(nivelActual);
    matriz = new MatrizBloques(escena);
    matriz->construirDesdeEstado(configuracion, guardada.tipos, guardada.golpes);
    if (matriz->restantes() == 0)               // archivo dañado o sin bloques: se usa un diseño nuevo
        matriz->construir(configuracion, 0);

    vidas = std::clamp(guardada.vidas, 1, Const::VIDAS_MAXIMAS);
    puntos = guardada.puntos;
    puntosAlEmpezarNivel = guardada.puntos;
    segundosRestantes = std::max(1, guardada.segundosRestantes);
    segundosUsados = guardada.segundosUsados;
    segundosDeJuego = guardada.segundosUsados;
    rapidezActual = configuracion.rapidezInicial;
    varianteActual = 0;

    hud->ocultarMensaje();
    reiniciarMotor();
    prepararPelotaPegada();
    aplicarEfectos();
    refrescarHud();
}

/**
 * MODO LIBRE: matriz de 17 filas que empieza con 5 filas generadas al azar.
 * Sin tiempo límite: dura hasta perder las 3 vidas o hasta que un bloque llegue abajo.
 */
void Partida::iniciarModoLibre()
{
    limpiarNivel();
    prepararModo(true);

    nivelActual = Niveles::NIVEL_MODO_LIBRE;
    libre.reiniciar();
    vidas = Const::VIDAS_INICIALES;
    puntos = 0;
    puntosAlEmpezarNivel = 0;
    segundosRestantes = 0;
    segundosUsados = 0;
    segundosDeJuego = 0;
    rapidezActual = libre.rapidez();

    matriz = new MatrizBloques(escena);
    matriz->construirVacia(Const::FILAS_MODO_LIBRE, TODOS_LOS_POWERUPS);
    for (int i = 0; i < Const::FILAS_INICIALES_LIBRE; ++i) {
        int codigos[Const::COLUMNAS];
        libre.generarFila(codigos);
        matriz->bajarUnaFila(codigos, libre.probabilidadPremio());
    }

    hud->ocultarMensaje();
    reiniciarMotor();
    prepararPelotaPegada();
    aplicarEfectos();
    refrescarHud();
}

void Partida::reiniciarNivel()
{
    if (estadoActual == Estado::Inactiva)
        return;
    if (modoLibre) {
        abandonar();                    // la partida que se deja también cuenta para el ranking
        iniciarModoLibre();
        return;
    }
    iniciarNivel(nivelActual, puntosAlEmpezarNivel, Const::VIDAS_INICIALES, varianteActual);
}

void Partida::abandonar()
{
    if (modoLibre && !puntajeRegistrado && estadoActual != Estado::Inactiva && puntos > 0)
        registrarModoLibre();
}

/** Libera todo y deja la partida inactiva (al volver al menú o cerrar). */
void Partida::detener()
{
    limpiarNivel();
    estadoActual = Estado::Inactiva;
    hud->ocultarMensaje();
}

/**
 * Limpia lo que haya en el hilo de física (pelotas y proyectiles de la vida anterior)
 * y le entrega de nuevo la matriz. El motor queda en pausa hasta lanzar la pelota.
 */
void Partida::reiniciarMotor()
{
    nivelActivo = false;
    motor->detenerYLimpiar();
    QCoreApplication::sendPostedEvents(this, QEvent::MetaCall);
    vaciarVistasProyectiles();

    motor->cargarNivel(matriz, rapidezActual);
    motor->actualizarPaleta(paleta->rect());
    motor->pausar(true);
    bombaLista = false;              // el motor la descartó al limpiarse
    aplicarEfectos();                // vuelve a enviarle escudo y fuego, si siguen activos
    nivelActivo = true;
}

/** Coloca una pelota nueva sobre la paleta, esperando que el jugador la lance. */
void Partida::prepararPelotaPegada()
{
    // Quita cualquier pelota anterior que siguiera dibujada.
    while (!vistasPelotas.estaVacia())
        delete vistasPelotas.desencolar();

    const int id = reservarId();
    crearVistaPelota(id);
    pelotaPegada = buscarVistaPelota(id);
    estadoActual = Estado::Esperando;
    reloj.restart();
}

void Partida::lanzarPelota()
{
    if (!pelotaPegada)
        return;

    const double angulo = (QRandomGenerator::global()->generateDouble() * 2.0 - 1.0) * ANGULO_LANZAMIENTO_MAX;
    motor->lanzarPelota(pelotaPegada->id(), paleta->centroX(),
                        paleta->arriba() - Const::PELOTA_RADIO - 1, angulo);
    motor->pausar(false);
    pelotaPegada = nullptr;          // desde ahora la mueve el motor
    estadoActual = Estado::Jugando;
    reloj.restart();
}

/** Láser temporal: dos disparos, uno por cada lado de la paleta. */
void Partida::dispararLaser()
{
    if (enfriamientoLaser > 0)
        return;
    const QRectF rectPaleta = paleta->rect();
    motor->dispararLaser(reservarId(), rectPaleta.left() + rectPaleta.width() * 0.2, rectPaleta.top() - 4);
    motor->dispararLaser(reservarId(), rectPaleta.right() - rectPaleta.width() * 0.2, rectPaleta.top() - 4);
    enfriamientoLaser = Const::LASER_ENFRIAMIENTO;
    sonido(static_cast<int>(GestorAudio::Efecto::Laser));
}

// =============================================================================
// Entrada del jugador
// =============================================================================

void Partida::accionPrincipal()
{
    switch (estadoActual) {
    case Estado::Esperando:
        lanzarPelota();
        break;
    case Estado::Jugando:
        if (efectos.laserActivo())
            dispararLaser();
        break;
    case Estado::NivelCompletado:
        iniciarNivel(nivelActual + 1, puntos, vidas);
        break;
    default:
        break;
    }
}

void Partida::alternarPausa()
{
    if (estadoActual == Estado::Pausa) {
        estadoActual = estadoAntesDePausa;
        motor->pausar(estadoActual != Estado::Jugando);
        hud->ocultarMensaje();
        emit menuOcultado();
        reloj.restart();
    } else if (estadoActual == Estado::Jugando || estadoActual == Estado::Esperando) {
        estadoAntesDePausa = estadoActual;
        estadoActual = Estado::Pausa;
        motor->pausar(true);
        emit menuSolicitado(Estado::Pausa, "PAUSA", "");
    }
}


void Partida::moverPaletaIzquierda(bool activa) { paleta->ordenarIzquierda(activa); }
void Partida::moverPaletaDerecha(bool activa) { paleta->ordenarDerecha(activa); }

void Partida::seguirRaton(double xEscena)
{
    if (estadoActual == Estado::Esperando || estadoActual == Estado::Jugando)
        paleta->centrarEn(xEscena);
}

/** Copia el estado actual para guardarlo. El motor se sincroniza primero para leer la matriz sin carreras. */
PartidaGuardada Partida::capturarEstado()
{
    PartidaGuardada guardada;
    if (!matriz || modoLibre)       // el modo libre no se guarda
        return guardada;

    motor->pausar(true);
    motor->sincronizar();

    guardada.nivel = nivelActual;
    guardada.vidas = vidas;
    guardada.puntos = puntos;
    guardada.segundosRestantes = static_cast<int>(std::ceil(segundosRestantes));
    guardada.segundosUsados = static_cast<int>(segundosUsados);
    matriz->exportarEstado(guardada.tipos, guardada.golpes);
    return guardada;
}

// =============================================================================
// Bucle principal (hilo principal, ~60 veces por segundo)
// =============================================================================

void Partida::actualizar()
{
    const double dt = std::min(reloj.restart() / 1000.0, 0.05);
    if (estadoActual == Estado::Inactiva || estadoActual == Estado::Pausa)
        return;

    paleta->mover(dt);
    if (nivelActivo)
        motor->actualizarPaleta(paleta->rect());

    if (estadoActual == Estado::Esperando && pelotaPegada) {
        pelotaPegada->colocar(paleta->centroX(), paleta->arriba() - Const::PELOTA_RADIO - 1);
    } else if (estadoActual == Estado::Jugando) {
        if (!modoLibre)
            segundosRestantes -= dt;
        segundosUsados += dt;
        segundosDeJuego += dt;
        enfriamientoLaser = std::max(0.0, enfriamientoLaser - dt);

        if (efectos.actualizar(dt))
            aplicarEfectos();
        hud->mostrarEfectos(textoEfectos());

        actualizarRapidez();
        moverPowerUps(dt);

        if (modoLibre) {
            actualizarModoLibre(dt);        // bajada, caos y lluvia de premios (sin tiempo límite)
        } else if (segundosRestantes <= 0) {
            segundosRestantes = 0;
            terminarPartida("TIEMPO AGOTADO");
        }
    }
    refrescarHud();
}

/**
 * Velocidad de la pelota = velocidad del nivel (en el nivel 3 aumenta con el tiempo)
 * por el factor del power-up de velocidad. Solo se avisa al motor si cambió.
 */
void Partida::actualizarRapidez()
{
    double rapidezNivel = libre.rapidez();          // modo libre: sube con la oleada
    if (!modoLibre) {
        const Niveles::ConfiguracionNivel &configuracion = Niveles::configuracion(nivelActual);
        rapidezNivel = std::min(configuracion.rapidezMaxima,
                                configuracion.rapidezInicial + configuracion.aceleracion * segundosDeJuego);
    }
    const double objetivo = rapidezNivel * efectos.factorVelocidad();
    if (std::fabs(objetivo - rapidezActual) >= 1.0) {
        rapidezActual = objetivo;
        motor->fijarRapidez(rapidezActual);
    }
}

/**
 * Hace caer los power-ups. Como están en una cola, se recorre por rotación:
 * se saca cada uno, se mueve y se vuelve a encolar solo si sigue en juego.
 */
void Partida::moverPowerUps(double dt)
{
    const QRectF rectPaleta = paleta->rect();
    const int cantidad = powerUpsCayendo.tamano();
    for (int i = 0; i < cantidad; ++i) {
        PowerUp *powerUp = powerUpsCayendo.desencolar();
        powerUp->caer(dt);

        if (powerUp->rect().intersects(rectPaleta)) {
            atrapar(powerUp);
            delete powerUp;
        } else if (powerUp->salioDePantalla()) {
            delete powerUp;
        } else {
            powerUpsCayendo.encolar(powerUp);
        }
    }
}

void Partida::atrapar(PowerUp *powerUp)
{
    powerUp->aplicar(*this);
    hud->mostrarAviso(powerUp->aviso(), powerUp->color());
    sonido(static_cast<int>(powerUp->esBeneficioso() ? GestorAudio::Efecto::PowerUpBueno
                                                     : GestorAudio::Efecto::PowerUpMalo));
}

// =============================================================================
// Power-ups (interfaz ReceptorPowerUps)
// =============================================================================

void Partida::activarEfectoTemporal(TipoPowerUp tipo)
{
    // En el modo caos los efectos duran menos: llegan tantos que se van turnando.
    const double factor = modoLibre ? libre.factorDuracionEfectos() : 1.0;
    efectos.activar(tipo, duracionDe(tipo) * factor);
    aplicarEfectos();
}

double Partida::duracionDe(TipoPowerUp tipo) const
{
    switch (tipo) {
    case TipoPowerUp::Fuego:    return Const::DURACION_FUEGO;
    case TipoPowerUp::Congelar: return Const::DURACION_CONGELAR;
    default:                    return Const::DURACION_EFECTO;
    }
}

/** La bomba no tiene duración: queda armada hasta que la pelota toque un bloque. */
void Partida::armarBomba()
{
    if (!nivelActivo)
        return;
    bombaLista = true;
    motor->armarBomba(true);
    hud->mostrarEfectos(textoEfectos());
}

void Partida::agregarPelotasExtra(int cantidad)
{
    if (estadoActual != Estado::Jugando)
        return;
    motor->agregarPelotasExtra(siguienteId, cantidad);
    siguienteId += cantidad;
}

void Partida::sumarVida()
{
    vidas = std::min(vidas + 1, Const::VIDAS_MAXIMAS);
    sonido(static_cast<int>(GestorAudio::Efecto::VidaExtra));
}

/**
 * Aplica el resultado combinado de los efectos activos: ancho de la paleta, escudo y fuego
 * (estos dos se le envían al motor, que es quien hace rebotar y romper).
 */
void Partida::aplicarEfectos()
{
    paleta->fijarAncho(Const::PALETA_ANCHO * efectos.factorAncho());

    const bool escudo = efectos.escudoActivo();
    const bool fuego = efectos.fuegoActivo();
    motor->fijarEscudo(escudo);
    motor->fijarFuego(fuego);
    lineaEscudo->setVisible(escudo);
    vistasPelotas.paraCada([fuego](VistaPelota *vista) { vista->setFuego(fuego); });

    hud->mostrarEfectos(textoEfectos());
}

/** Efectos para el HUD: los temporales de la pila y, si la hay, la bomba armada. */
QString Partida::textoEfectos() const
{
    QString texto = efectos.resumenParaHud();
    if (bombaLista)
        texto = texto.isEmpty() ? QString("BOMBA") : QString("BOMBA   ") + texto;
    return texto;
}

/** Puntos = base x (puntos dobles) x (combo, solo en el modo libre). */
void Partida::sumarPuntos(int puntosBase)
{
    const int combo = modoLibre ? libre.multiplicadorCombo() : 1;
    puntos += puntosBase * efectos.multiplicadorPuntos() * combo;
}

// =============================================================================
// Vistas de las pelotas y proyectiles (colas)
// =============================================================================

VistaPelota *Partida::buscarVistaPelota(int id) const
{
    VistaPelota *encontrada = nullptr;
    vistasPelotas.paraCada([&](VistaPelota *vista) {
        if (vista->id() == id)
            encontrada = vista;
    });
    return encontrada;
}

void Partida::crearVistaPelota(int id)
{
    VistaPelota *vista = new VistaPelota(id, escena);
    vista->setFuego(efectos.fuegoActivo());
    vistasPelotas.encolar(vista);
}

/** Quita una vista concreta de la cola por rotación: las demás vuelven a encolarse en el mismo orden. */
void Partida::quitarVistaPelota(int id)
{
    const int cantidad = vistasPelotas.tamano();
    for (int i = 0; i < cantidad; ++i) {
        VistaPelota *vista = vistasPelotas.desencolar();
        if (vista->id() == id)
            delete vista;
        else
            vistasPelotas.encolar(vista);
    }
}

VistaProyectil *Partida::buscarVistaProyectil(int id) const
{
    VistaProyectil *encontrado = nullptr;
    vistasProyectiles.paraCada([&](VistaProyectil *vista) {
        if (vista->id() == id)
            encontrado = vista;
    });
    return encontrado;
}

void Partida::quitarVistaProyectil(int id)
{
    const int cantidad = vistasProyectiles.tamano();
    for (int i = 0; i < cantidad; ++i) {
        VistaProyectil *vista = vistasProyectiles.desencolar();
        if (vista->id() == id)
            delete vista;
        else
            vistasProyectiles.encolar(vista);
    }
}

void Partida::vaciarVistasProyectiles()
{
    while (!vistasProyectiles.estaVacia())
        delete vistasProyectiles.desencolar();
}

void Partida::vaciarVistasYPowerUps()
{
    while (!vistasPelotas.estaVacia())
        delete vistasPelotas.desencolar();
    pelotaPegada = nullptr;
    vaciarVistasProyectiles();
    while (!powerUpsCayendo.estaVacia())
        delete powerUpsCayendo.desencolar();
}

// =============================================================================
// Señales del hilo de física (se ejecutan en el hilo principal)
// =============================================================================

void Partida::alMoverPelota(int id, double x, double y)
{
    if (!nivelActivo)
        return;
    VistaPelota *vista = buscarVistaPelota(id);
    if (!vista) {                       // pelota nueva creada por el motor (multipelota)
        crearVistaPelota(id);
        vista = buscarVistaPelota(id);
    }
    vista->colocar(x, y);
}

void Partida::alPerderPelota(int id)
{
    if (nivelActivo)
        quitarVistaPelota(id);
}

/** Se perdió la última pelota: cuesta una vida o termina la partida. */
void Partida::alQuedarseSinPelotas()
{
    if (!nivelActivo || estadoActual != Estado::Jugando)
        return;

    --vidas;
    sonido(static_cast<int>(GestorAudio::Efecto::VidaPerdida));
    if (modoLibre)
        libre.registrarVidaPerdida();    // el combo se corta
    efectos.deshacerTodos();
    aplicarEfectos();
    while (!powerUpsCayendo.estaVacia())
        delete powerUpsCayendo.desencolar();

    if (vidas <= 0) {
        terminarPartida("GAME OVER");
        return;
    }
    reiniciarMotor();
    prepararPelotaPegada();
}

void Partida::alMoverProyectil(int id, double x, double y)
{
    if (!nivelActivo)
        return;
    VistaProyectil *vista = buscarVistaProyectil(id);
    if (!vista) {
        vista = new VistaProyectil(id, escena);
        vistasProyectiles.encolar(vista);
    }
    vista->colocar(x, y);
}

void Partida::alEliminarProyectil(int id)
{
    if (nivelActivo)
        quitarVistaProyectil(id);
}

void Partida::alGolpearBloque(int fila, int columna, int golpesRestantes)
{
    if (!nivelActivo || !matriz)
        return;
    matriz->actualizarAspecto(fila, columna, golpesRestantes);
    sumarPuntos(Const::PUNTOS_GOLPE_REFORZADO);
}

/** Un bloque fue destruido: se suman puntos, se libera su objeto gráfico y quizá suelta un power-up. */
void Partida::alDestruirBloque(int fila, int columna, int premio, double centroX, double centroY)
{
    if (!nivelActivo || !matriz)
        return;

    const TipoBloque original = matriz->tipoOriginalDe(fila, columna);
    int puntosBase = Const::PUNTOS_BLOQUE_SIMPLE;
    if (original == TipoBloque::Reforzado)
        puntosBase = Const::PUNTOS_ROMPER_REFORZADO;
    else if (original == TipoBloque::Indestructible)    // solo la bomba rompe metálicos
        puntosBase = Const::PUNTOS_ROMPER_METAL;
    sumarPuntos(puntosBase);
    matriz->liberarBloqueGrafico(fila, columna);
    sonido(static_cast<int>(GestorAudio::Efecto::BloqueDestruido));

    if (modoLibre) {
        if (libre.registrarBloqueDestruido())          // el medidor se llenó
            entrarCaos();
        // En el caos casi todo suelta premio: también los bloques que no traían uno.
        if (libre.enCaos() && premio < 0 && original != TipoBloque::Indestructible
            && QRandomGenerator::global()->generateDouble() < Const::PROBABILIDAD_PREMIO_EXTRA_CAOS)
            premio = static_cast<int>(premioAlAzar(true));
    }

    if (premio >= 0 && premio < static_cast<int>(TipoPowerUp::Cantidad)) {
        PowerUp *nuevo = PowerUp::crear(static_cast<TipoPowerUp>(premio), centroX, centroY, escena);
        if (nuevo)
            powerUpsCayendo.encolar(nuevo);
    }
}

void Partida::alDesplazarFila(int fila, double desplazamiento)
{
    if (nivelActivo && matriz)
        matriz->colocarFila(fila, desplazamiento);
}

void Partida::alRebotar(int tipoRebote)
{
    if (!nivelActivo)
        return;
    switch (tipoRebote) {
    case MotorFisica::Pared:        sonido(static_cast<int>(GestorAudio::Efecto::ReboteParedes)); break;
    case MotorFisica::Paleta:
        sonido(static_cast<int>(GestorAudio::Efecto::RebotePaleta));
        if (modoLibre)
            libre.registrarRebotePaleta();          // tocar la paleta corta el combo
        break;
    case MotorFisica::Metal:        sonido(static_cast<int>(GestorAudio::Efecto::GolpeMetal)); break;
    case MotorFisica::GolpeBloque:  sonido(static_cast<int>(GestorAudio::Efecto::GolpeBloque)); break;
    default: break;
    }
}

void Partida::alDespejarNivel()
{
    if (!nivelActivo || estadoActual != Estado::Jugando)
        return;
    if (modoLibre) {
        // Modo libre: dejar la matriz vacía da un bonus y entran de golpe filas nuevas.
        const int bonus = Const::PUNTOS_MURO_DESPEJADO * libre.oleada();
        puntos += bonus;
        hud->mostrarAviso(QString("¡MURO DESPEJADO! +%1").arg(bonus), Tema::EXITO);
        bajarFilas(Const::FILAS_INICIALES_LIBRE, false);
        return;
    }
    terminarNivelConExito();
}

/** La bomba estalló: aviso, sonido y un destello que se borra solo. */
void Partida::alExplotarBomba(double x, double y)
{
    if (!nivelActivo)
        return;
    bombaLista = false;
    hud->mostrarEfectos(textoEfectos());
    hud->mostrarAviso("¡BUM!", Tema::POWERUP_BOMBA);
    sonido(static_cast<int>(GestorAudio::Efecto::GolpeMetal));

    constexpr double RADIO = 1.6 * (Const::BLOQUE_ANCHO + Const::BLOQUE_SEP);
    QColor color = Tema::POWERUP_BOMBA;
    color.setAlpha(140);
    QGraphicsEllipseItem *destello = escena->addEllipse(x - RADIO, y - RADIO, 2 * RADIO, 2 * RADIO,
                                                         QPen(Tema::ACENTO, 3), QBrush(color));
    destello->setZValue(9);
    QGraphicsScene *escenaJuego = escena;
    QTimer::singleShot(220, this, [escenaJuego, destello]() {
        escenaJuego->removeItem(destello);
        delete destello;
    });
}

// =============================================================================
// Fin de nivel y de partida
// =============================================================================

void Partida::terminarNivelConExito()
{
    motor->pausar(true);
    efectos.deshacerTodos();
    aplicarEfectos();
    while (!powerUpsCayendo.estaVacia())
        delete powerUpsCayendo.desencolar();

    // Bonus por los segundos que sobraron: premia decidir rápido.
    const int segundosSobrantes = static_cast<int>(segundosRestantes);
    const int bonus = segundosSobrantes * Const::PUNTOS_POR_SEGUNDO_SOBRANTE;
    puntos += bonus;
    sonido(static_cast<int>(GestorAudio::Efecto::NivelCompletado));

    const int usados = static_cast<int>(std::round(segundosUsados));
    emit nivelCompletado(nivelActual, puntos, usados);

    if (nivelActual >= Niveles::TOTAL) {
        estadoActual = Estado::Victoria;
        emit menuSolicitado(Estado::Victoria, "JUEGO COMPLETADO",
                            QString("Bonus de tiempo: +%1\nPuntos finales: %2").arg(bonus).arg(puntos));
        emit juegoCompletado(puntos, usados);
    } else {
        estadoActual = Estado::NivelCompletado;
        emit menuSolicitado(Estado::NivelCompletado, QString("NIVEL %1 COMPLETADO").arg(nivelActual),
                            QString("Bonus de tiempo: +%1\nPuntos: %2").arg(bonus).arg(puntos));
    }
}

void Partida::terminarPartida(const QString &titulo)
{
    motor->pausar(true);
    estadoActual = Estado::Derrota;
    sonido(static_cast<int>(GestorAudio::Efecto::GameOver));
    if (modoLibre) {
        const int segundos = static_cast<int>(segundosUsados);
        emit menuSolicitado(Estado::Derrota, titulo,
                            QString("Puntos: %1\nOleada %2   Tiempo %3:%4")
                                .arg(puntos).arg(libre.oleada())
                                .arg(segundos / 60, 2, 10, QChar('0')).arg(segundos % 60, 2, 10, QChar('0')));
        registrarModoLibre();
        return;
    }
    emit menuSolicitado(Estado::Derrota, titulo, QString("Puntos: %1").arg(puntos));
    emit partidaPerdida(nivelActual, puntos, static_cast<int>(std::round(segundosUsados)));
}

// =============================================================================
// Modo libre
// =============================================================================

/** Un cuadro del modo libre: reloj de bajada, caos (tinte que late) y lluvia de power-ups. */
void Partida::actualizarModoLibre(double dt)
{
    const EventosModoLibre eventos = libre.avanzar(dt, efectos.congelado());

    if (eventos.terminaCaos)
        salirCaos();
    if (eventos.soltarPremio)
        soltarPremioDelCielo();

    if (libre.enCaos()) {
        faseCaos += dt;
        QColor tinte = Tema::CAOS;
        tinte.setAlpha(35 + static_cast<int>(25 * (1 + std::sin(faseCaos * 5))));
        veloCaos->setBrush(QBrush(tinte));
    }

    if (eventos.bajarFila)
        bajarFilas(1, true);
}

/**
 * Baja la matriz "cantidad" filas. Es el punto delicado entre los dos hilos:
 *  1) Se pausa el motor y se ESPERA a que lo confirme (sincronizar): desde ahí el hilo de
 *     física no toca la matriz.
 *  2) Se atienden las señales que el motor ya había enviado, con los índices de fila viejos
 *     (si no, un "bloque destruido en la fila 5" llegaría después y borraría otro bloque).
 *  3) Se rotan las filas (MatrizBloques::bajarUnaFila) y se reanuda el motor.
 */
void Partida::bajarFilas(int cantidad, bool cuentaParaOleada)
{
    if (!matriz)
        return;
    motor->pausar(true);
    motor->sincronizar();
    QCoreApplication::sendPostedEvents(this, QEvent::MetaCall);

    // Esas señales pudieron cambiar el estado (por ejemplo, se perdió la última pelota).
    if (!nivelActivo || !matriz || (estadoActual != Estado::Jugando && estadoActual != Estado::Esperando))
        return;

    bool llegaronAbajo = false;
    for (int i = 0; i < cantidad && !llegaronAbajo; ++i) {
        int codigos[Const::COLUMNAS];
        libre.generarFila(codigos);
        llegaronAbajo = matriz->bajarUnaFila(codigos, libre.probabilidadPremio());

        if (cuentaParaOleada) {
            const ResultadoBajada resultado = libre.contarBajada();
            if (resultado.subeOleada)
                hud->mostrarAviso(QString("OLEADA %1").arg(libre.oleada()), Tema::ACENTO);
            if (resultado.empiezaCaos)
                entrarCaos();
        }
    }
    motor->reiniciarAvisoNivel();

    if (llegaronAbajo) {
        terminarPartida("¡LOS BLOQUES LLEGARON!");
        return;
    }
    if (estadoActual == Estado::Jugando)
        motor->pausar(false);
}

void Partida::entrarCaos()
{
    faseCaos = 0;
    veloCaos->show();
    hud->mostrarAviso(libre.esCaosPermanente() ? "¡CAOS TOTAL!" : "¡MODO CAOS!", Tema::CAOS);
    sonido(static_cast<int>(GestorAudio::Efecto::NivelCompletado));
}

void Partida::salirCaos()
{
    veloCaos->hide();
    hud->mostrarAviso("FIN DEL CAOS", Tema::BORDE);
}

/** Lluvia del caos: un power-up al azar cae desde arriba en una columna al azar. */
void Partida::soltarPremioDelCielo()
{
    const double x = 40 + QRandomGenerator::global()->generateDouble() * (Const::ANCHO - 80);
    PowerUp *nuevo = PowerUp::crear(premioAlAzar(true), x, Const::ZONA_HUD + 14, escena);
    if (nuevo)
        powerUpsCayendo.encolar(nuevo);
}

/** Cualquier power-up al azar. En el caos se excluye la vida extra, que si no lloverían vidas. */
TipoPowerUp Partida::premioAlAzar(bool sinVidaExtra) const
{
    const int total = static_cast<int>(TipoPowerUp::Cantidad);
    int tipo = QRandomGenerator::global()->bounded(sinVidaExtra ? total - 1 : total);
    if (sinVidaExtra && tipo >= static_cast<int>(TipoPowerUp::VidaExtra))
        ++tipo;                     // salta la vida extra
    return static_cast<TipoPowerUp>(tipo);
}

/** El modo libre no se guarda: solo su puntaje entra al ranking (una vez por partida). */
void Partida::registrarModoLibre()
{
    if (puntajeRegistrado)
        return;
    puntajeRegistrado = true;
    emit modoLibreTerminado(puntos, static_cast<int>(std::round(segundosUsados)), libre.oleada());
}

// =============================================================================
// Utilidades
// =============================================================================

/** Actualiza el HUD solo si algún dato cambió (evita recalcular textos 60 veces por segundo). */
void Partida::refrescarHud()
{
    if (modoLibre) {
        const int segundosJugados = static_cast<int>(segundosUsados);
        const int multiplicador = efectos.multiplicadorPuntos();
        const int combo = libre.multiplicadorCombo();
        if (vidas != hudVidas || puntos != hudPuntos || segundosJugados != hudSegundos
            || multiplicador != hudMultiplicador || libre.oleada() != hudOleada || combo != hudCombo) {
            hudVidas = vidas;
            hudPuntos = puntos;
            hudSegundos = segundosJugados;
            hudMultiplicador = multiplicador;
            hudOleada = libre.oleada();
            hudCombo = combo;
            hud->actualizarLibre(vidas, libre.oleada(), segundosJugados, puntos, multiplicador, combo);
        }
        // El medidor tiene su propio control de cambios dentro del HUD.
        hud->mostrarCaos(libre.llenadoCaos(), libre.enCaos(), libre.esCaosPermanente(),
                         static_cast<int>(std::ceil(libre.segundosParaBajar())), efectos.congelado());
        return;
    }

    const int segundos = static_cast<int>(std::ceil(std::max(0.0, segundosRestantes)));
    const int multiplicador = efectos.multiplicadorPuntos();
    if (vidas == hudVidas && puntos == hudPuntos && segundos == hudSegundos
        && multiplicador == hudMultiplicador && nivelActual == hudNivel)
        return;

    hudVidas = vidas;
    hudPuntos = puntos;
    hudSegundos = segundos;
    hudMultiplicador = multiplicador;
    hudNivel = nivelActual;
    hud->actualizar(vidas, nivelActual, QString::fromUtf8(Niveles::configuracion(nivelActual).nombre),
                    segundos, puntos, multiplicador);
}

void Partida::sonido(int efecto) const
{
    if (audio)
        audio->reproducirEfecto(static_cast<GestorAudio::Efecto>(efecto));
}
