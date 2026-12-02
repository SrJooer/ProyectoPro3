#include "Partida.h"
#include "Constantes.h"
#include "GestorAudio.h"
#include "Hud.h"
#include "MatrizBloques.h"
#include "MotorFisica.h"
#include "Paleta.h"
#include "Tema.h"
#include "VistasMoviles.h"

#include <QCoreApplication>
#include <QRandomGenerator>
#include <QThread>
#include <QTimer>

#include <algorithm>
#include <cmath>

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
    hiloFisica->start();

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
    nivelActivo = false;
    motor->detenerYLimpiar();
    QCoreApplication::sendPostedEvents(this, QEvent::MetaCall);

    vaciarVistasYPowerUps();
    efectos.deshacerTodos();
    if (paleta)
        paleta->fijarAncho(Const::PALETA_ANCHO);

    delete matriz;
    matriz = nullptr;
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

void Partida::reiniciarNivel()
{
    if (estadoActual == Estado::Inactiva)
        return;
    iniciarNivel(nivelActual, puntosAlEmpezarNivel, Const::VIDAS_INICIALES, varianteActual);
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
        reloj.restart();
    } else if (estadoActual == Estado::Jugando || estadoActual == Estado::Esperando) {
        estadoAntesDePausa = estadoActual;
        estadoActual = Estado::Pausa;
        motor->pausar(true);
        hud->mostrarMensaje("PAUSA",
                            "ESC   continuar\nR     reiniciar nivel\nG     guardar partida\nM     menú principal");
    }
}

void Partida::alternarVectores()
{
    vectoresVisibles = !vectoresVisibles;
    vistasPelotas.paraCada([this](VistaPelota *vista) { vista->mostrarVector(vectoresVisibles); });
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
    if (!matriz)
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
        pelotaPegada->colocar(paleta->centroX(), paleta->arriba() - Const::PELOTA_RADIO - 1, 0, 0);
    } else if (estadoActual == Estado::Jugando) {
        segundosRestantes -= dt;
        segundosUsados += dt;
        segundosDeJuego += dt;
        enfriamientoLaser = std::max(0.0, enfriamientoLaser - dt);

        if (efectos.actualizar(dt))
            aplicarEfectos();
        hud->mostrarEfectos(efectos.resumenParaHud());

        actualizarRapidez();
        moverPowerUps(dt);

        if (segundosRestantes <= 0) {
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
    const Niveles::ConfiguracionNivel &configuracion = Niveles::configuracion(nivelActual);
    const double rapidezNivel = std::min(configuracion.rapidezMaxima,
                                         configuracion.rapidezInicial + configuracion.aceleracion * segundosDeJuego);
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
    efectos.activar(tipo, Const::DURACION_EFECTO);
    aplicarEfectos();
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

/** Aplica a la paleta el resultado combinado de los efectos activos. */
void Partida::aplicarEfectos()
{
    paleta->fijarAncho(Const::PALETA_ANCHO * efectos.factorAncho());
    hud->mostrarEfectos(efectos.resumenParaHud());
}

void Partida::sumarPuntos(int puntosBase)
{
    puntos += puntosBase * efectos.multiplicadorPuntos();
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
    vista->mostrarVector(vectoresVisibles);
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

void Partida::alMoverPelota(int id, double x, double y, double vx, double vy)
{
    if (!nivelActivo)
        return;
    VistaPelota *vista = buscarVistaPelota(id);
    if (!vista) {                       // pelota nueva creada por el motor (multipelota)
        crearVistaPelota(id);
        vista = buscarVistaPelota(id);
    }
    vista->colocar(x, y, vx, vy);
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
    matriz->actualizarColor(fila, columna, golpesRestantes);
    sumarPuntos(Const::PUNTOS_GOLPE_REFORZADO);
}

/** Un bloque fue destruido: se suman puntos, se libera su objeto gráfico y quizá suelta un power-up. */
void Partida::alDestruirBloque(int fila, int columna, int premio, double centroX, double centroY)
{
    if (!nivelActivo || !matriz)
        return;

    const bool eraReforzado = matriz->tipoOriginalDe(fila, columna) == TipoBloque::Reforzado;
    sumarPuntos(eraReforzado ? Const::PUNTOS_ROMPER_REFORZADO : Const::PUNTOS_BLOQUE_SIMPLE);
    matriz->liberarBloqueGrafico(fila, columna);
    sonido(static_cast<int>(GestorAudio::Efecto::BloqueDestruido));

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
    case MotorFisica::Paleta:       sonido(static_cast<int>(GestorAudio::Efecto::RebotePaleta)); break;
    case MotorFisica::Metal:        sonido(static_cast<int>(GestorAudio::Efecto::GolpeMetal)); break;
    case MotorFisica::GolpeBloque:  sonido(static_cast<int>(GestorAudio::Efecto::GolpeBloque)); break;
    default: break;
    }
}

void Partida::alDespejarNivel()
{
    if (nivelActivo && estadoActual == Estado::Jugando)
        terminarNivelConExito();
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
        hud->mostrarMensaje("JUEGO COMPLETADO",
                            QString("Bonus de tiempo: +%1\nPuntos finales: %2\n\nM     menú principal")
                                .arg(bonus).arg(puntos));
        emit juegoCompletado(puntos, usados);
    } else {
        estadoActual = Estado::NivelCompletado;
        hud->mostrarMensaje(QString("NIVEL %1 COMPLETADO").arg(nivelActual),
                            QString("Bonus de tiempo: +%1\nPuntos: %2\n\nESPACIO   siguiente nivel\nM         menú principal")
                                .arg(bonus).arg(puntos));
    }
}

void Partida::terminarPartida(const QString &titulo)
{
    motor->pausar(true);
    estadoActual = Estado::Derrota;
    sonido(static_cast<int>(GestorAudio::Efecto::GameOver));
    hud->mostrarMensaje(titulo, QString("Puntos: %1\n\nR     reintentar nivel\nM     menú principal").arg(puntos));
    emit partidaPerdida(nivelActual, puntos, static_cast<int>(std::round(segundosUsados)));
}

// =============================================================================
// Utilidades
// =============================================================================

/** Actualiza el HUD solo si algún dato cambió (evita recalcular textos 60 veces por segundo). */
void Partida::refrescarHud()
{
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
