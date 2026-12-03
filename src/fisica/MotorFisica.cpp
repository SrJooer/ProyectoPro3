#include "MotorFisica.h"
#include "Constantes.h"
#include "MatrizBloques.h"
#include "Pelota.h"
#include "Proyectil.h"

#include <QElapsedTimer>
#include <QThread>
#include <QTimer>

#include <algorithm>
#include <cmath>

MotorFisica::MotorFisica(QObject *parent)
    : QObject(parent)
    , areaJuego(0, Const::ZONA_HUD, Const::ANCHO, Const::ALTO - Const::ZONA_HUD)
{
}

MotorFisica::~MotorFisica()
{
    limpiarInterno();
}

// =============================================================================
// Órdenes que llegan desde el hilo principal
// =============================================================================

/**
 * Ejecuta una orden DENTRO del hilo de física. Si quien llama ya está en ese
 * hilo (por ejemplo en las pruebas) se ejecuta directo; si no, se encola.
 * Con "esperar" el hilo llamador se bloquea hasta que la orden termine.
 */
void MotorFisica::ejecutar(const std::function<void()> &orden, bool esperar)
{
    if (QThread::currentThread() == thread()) {
        orden();
        return;
    }
    QMetaObject::invokeMethod(this, orden, esperar ? Qt::BlockingQueuedConnection : Qt::QueuedConnection);
}

void MotorFisica::cargarNivel(MatrizBloques *nuevaMatriz, double rapidez)
{
    ejecutar([this, nuevaMatriz, rapidez]() {
        limpiarInterno();
        matriz = nuevaMatriz;
        rapidezBase = rapidez;
        nivelAvisado = false;
    }, false);
}

void MotorFisica::lanzarPelota(int id, double x, double y, double anguloRad)
{
    ejecutar([this, id, x, y, anguloRad]() {
        Pelota *pelota = new Pelota(id, x, y, rapidezBase);
        pelota->lanzar(anguloRad);
        pelotas.encolar(pelota);
        huboPelotas = true;
    }, false);
}

/** Multipelota: clona la primera pelota activa y gira cada copia un poco para que se separen. */
void MotorFisica::agregarPelotasExtra(int primerId, int cantidad)
{
    ejecutar([this, primerId, cantidad]() {
        if (pelotas.estaVacia())
            return;
        const Pelota *referencia = pelotas.frente();
        for (int i = 0; i < cantidad && pelotas.tamano() < Const::MAX_PELOTAS; ++i) {
            Pelota *copia = new Pelota(primerId + i, referencia->x(), referencia->y(), rapidezBase);
            // Misma dirección que la original (ángulo medido desde la vertical)...
            copia->lanzar(std::atan2(referencia->vx(), -referencia->vy()));
            // ...girada a izquierda y derecha alternadamente para que las pelotas se separen.
            copia->girar((i % 2 == 0 ? 1 : -1) * (0.35 + 0.15 * (i / 2)));
            pelotas.encolar(copia);
        }
    }, false);
}

void MotorFisica::dispararLaser(int id, double x, double y)
{
    ejecutar([this, id, x, y]() {
        proyectiles.encolar(new Proyectil(id, x, y, -Const::LASER_VELOCIDAD));
    }, false);
}

void MotorFisica::actualizarPaleta(const QRectF &rectPaleta)
{
    ejecutar([this, rectPaleta]() { paleta = rectPaleta; }, false);
}

void MotorFisica::fijarRapidez(double rapidez)
{
    ejecutar([this, rapidez]() {
        rapidezBase = rapidez;
        pelotas.paraCada([rapidez](Pelota *pelota) { pelota->fijarRapidez(rapidez); });
    }, false);
}

void MotorFisica::armarBomba(bool armada)
{
    ejecutar([this, armada]() { bombaArmada = armada; }, false);
}

void MotorFisica::fijarEscudo(bool activo)
{
    ejecutar([this, activo]() { escudoActivo = activo; }, false);
}

void MotorFisica::fijarFuego(bool activo)
{
    ejecutar([this, activo]() { fuegoActivo = activo; }, false);
}

void MotorFisica::reiniciarAvisoNivel()
{
    ejecutar([this]() { nivelAvisado = false; }, false);
}

void MotorFisica::pausar(bool pausa)
{
    ejecutar([this, pausa]() {
        pausado = pausa;
        if (reloj)
            reloj->restart();
    }, false);
}

void MotorFisica::detenerYLimpiar()
{
    ejecutar([this]() {
        limpiarInterno();
        pausado = true;
    }, true);
}

void MotorFisica::sincronizar()
{
    ejecutar([]() {}, true);
}

/** Borra pelotas y proyectiles (cada uno con delete) y olvida la matriz. */
void MotorFisica::limpiarInterno()
{
    while (!pelotas.estaVacia())
        delete pelotas.desencolar();
    while (!proyectiles.estaVacia())
        delete proyectiles.desencolar();
    matriz = nullptr;
    huboPelotas = false;
    bombaArmada = false;   // la bomba se pierde con la vida; escudo y fuego los vuelve a fijar la partida
}

// =============================================================================
// Bucle de simulación
// =============================================================================

void MotorFisica::iniciar()
{
    reloj = new QElapsedTimer;
    reloj->start();

    temporizador = new QTimer(this);
    temporizador->setTimerType(Qt::PreciseTimer);
    connect(temporizador, &QTimer::timeout, this, &MotorFisica::alTemporizador);
    temporizador->start(Const::PASO_FISICA_MS);
}

void MotorFisica::alTemporizador()
{
    // Tiempo real transcurrido desde el paso anterior (limitado para evitar saltos enormes).
    const double dt = std::min(reloj->restart() / 1000.0, 0.05);
    avanzar(dt);
}

/**
 * Un paso de simulación. Se divide en subpasos pequeños para que una pelota
 * rápida no "atraviese" un bloque entre dos fotogramas (efecto túnel).
 */
void MotorFisica::avanzar(double dt)
{
    if (pausado || !matriz)
        return;

    const int subpasos = std::max(1, static_cast<int>(std::ceil(dt / Const::SUBPASO_MAXIMO)));
    const double paso = dt / subpasos;
    for (int i = 0; i < subpasos; ++i) {
        matriz->avanzarFilas(paso);
        moverPelotas(paso);
        moverProyectiles(paso);
    }

    if (huboPelotas && pelotas.estaVacia()) {
        huboPelotas = false;
        emit sinPelotas();
    }
    if (!nivelAvisado && matriz->restantes() == 0) {
        nivelAvisado = true;
        emit nivelDespejado();
    }

    if (++contadorPasos % Const::PASOS_POR_ENVIO == 0)
        publicarEstado();
}

/**
 * Cada pelota tiene su propio ciclo de física vectorial. Para poder quitar las
 * que se pierden se usa la rotación de la cola: se saca cada pelota, se actualiza
 * y se vuelve a encolar solo si sigue viva.
 */
void MotorFisica::moverPelotas(double paso)
{
    const int cantidad = pelotas.tamano();
    for (int i = 0; i < cantidad; ++i) {
        Pelota *pelota = pelotas.desencolar();

        pelota->mover(paso);
        if (escudoActivo && pelota->rebotarEscudo(Const::ESCUDO_Y))
            emit reboteSonoro(Pared);
        if (pelota->rebotarParedes(areaJuego))
            emit reboteSonoro(Pared);

        if (pelota->estaViva()) {
            if (pelota->rebotarPaleta(paleta))
                emit reboteSonoro(Paleta);
            const ResultadoChoque resultado = matriz->chocarPelota(*pelota, fuegoActivo);
            publicarResultado(resultado);
            if (bombaArmada && resultado.tipo != ResultadoChoque::Tipo::Ninguno)
                detonarBomba(resultado);
        }

        if (pelota->estaViva()) {
            pelotas.encolar(pelota);
        } else {
            emit pelotaPerdida(pelota->id());
            delete pelota;
        }
    }
}

/** Igual que las pelotas: un proyectil desaparece al tocar un bloque o salir por arriba. */
void MotorFisica::moverProyectiles(double paso)
{
    const int cantidad = proyectiles.tamano();
    for (int i = 0; i < cantidad; ++i) {
        Proyectil *proyectil = proyectiles.desencolar();
        proyectil->mover(paso);

        const ResultadoChoque resultado = matriz->chocarProyectil(*proyectil);
        const bool consumido = resultado.tipo != ResultadoChoque::Tipo::Ninguno
                               || proyectil->y() < areaJuego.top();
        if (!consumido) {
            proyectiles.encolar(proyectil);
            continue;
        }
        publicarResultado(resultado);
        emit proyectilEliminado(proyectil->id());
        delete proyectil;
    }
}

/** Convierte el resultado de un choque en señales para la pantalla y el sonido. */
void MotorFisica::publicarResultado(const ResultadoChoque &resultado)
{
    switch (resultado.tipo) {
    case ResultadoChoque::Tipo::Ninguno:
        break;
    case ResultadoChoque::Tipo::Metal:
        emit reboteSonoro(Metal);
        break;
    case ResultadoChoque::Tipo::Danado:
        emit reboteSonoro(GolpeBloque);
        emit bloqueGolpeado(resultado.fila, resultado.columna, resultado.golpesRestantes);
        break;
    case ResultadoChoque::Tipo::Destruido:
        emit bloqueDestruido(resultado.fila, resultado.columna, resultado.premio,
                             resultado.centroX, resultado.centroY);
        break;
    }
}

/** La bomba armada estalla en el bloque que acaba de golpear la pelota: 3x3 celdas, metálicos incluidos. */
void MotorFisica::detonarBomba(const ResultadoChoque &impacto)
{
    bombaArmada = false;
    ResultadoChoque destruidos[9];
    const int cantidad = matriz->explotar(impacto.fila, impacto.columna, destruidos);
    for (int i = 0; i < cantidad; ++i)
        publicarResultado(destruidos[i]);
    emit bombaExplotada(impacto.centroX, impacto.centroY);
}

/** Envía a la pantalla la posición actual de cada pelota, proyectil y fila móvil. */
void MotorFisica::publicarEstado()
{
    pelotas.paraCada([this](Pelota *pelota) {
        emit pelotaMovida(pelota->id(), pelota->x(), pelota->y());
    });
    proyectiles.paraCada([this](Proyectil *proyectil) {
        emit proyectilMovido(proyectil->id(), proyectil->x(), proyectil->y());
    });
    for (int fila = 0; fila < matriz->numFilas(); ++fila) {
        if (matriz->filaSeMueve(fila))
            emit filaDesplazada(fila, matriz->desplazamientoFila(fila));
    }
}
