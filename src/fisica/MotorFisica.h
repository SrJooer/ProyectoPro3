#ifndef MOTORFISICA_H
#define MOTORFISICA_H

#include "Cola.h"

#include <QObject>
#include <QRectF>

#include <functional>

struct ResultadoChoque;
class MatrizBloques;
class Pelota;
class Proyectil;
class QElapsedTimer;
class QTimer;

/**
 * Motor de física: calcula las trayectorias y colisiones de TODAS las pelotas
 * (modo multipelota) y de los proyectiles láser en un HILO SECUNDARIO (QThread),
 * para que la interfaz gráfica nunca se congele.
 *
 * Reglas de oro de la concurrencia:
 *  1. Este objeto vive en el hilo secundario. Sus pelotas, proyectiles y la parte
 *     lógica de la matriz solo se tocan desde ese hilo.
 *  2. NO toca nada gráfico. Cuando algo cambia, emite una SEÑAL; la pantalla la
 *     recibe en el hilo principal (conexión en cola) y se redibuja allí.
 *  3. Los métodos públicos (lanzarPelota, pausar...) pueden llamarse desde el hilo
 *     principal: solo envían una orden que se ejecuta dentro del hilo de física.
 *
 * Estructuras de datos: las pelotas y los proyectiles están en Colas hechas a mano.
 */
class MotorFisica : public QObject
{
    Q_OBJECT

public:
    explicit MotorFisica(QObject *parent = nullptr);
    ~MotorFisica() override;

    // ---- Órdenes (seguras desde el hilo principal) ---------------------------
    void cargarNivel(MatrizBloques *matriz, double rapidez);
    void lanzarPelota(int id, double x, double y, double anguloRad);
    void agregarPelotasExtra(int primerId, int cantidad);
    void dispararLaser(int id, double x, double y);
    void actualizarPaleta(const QRectF &rectPaleta);
    void fijarRapidez(double rapidez);
    void armarBomba(bool armada);           // power-up Bomba: el próximo bloque golpeado explota
    void fijarEscudo(bool activo);          // power-up Escudo: piso temporal bajo la paleta
    void fijarFuego(bool activo);           // power-up Fuego: la pelota atraviesa los bloques
    /** Modo libre: tras rellenar la matriz, permite volver a avisar si queda vacía. */
    void reiniciarAvisoNivel();
    void pausar(bool pausa);
    /** BLOQUEANTE: espera a que el hilo termine su trabajo, borra todo y suelta la matriz. */
    void detenerYLimpiar();
    /** BLOQUEANTE: espera a que el hilo ejecute todas las órdenes enviadas antes (por ejemplo pausar). */
    void sincronizar();

public slots:
    /** Se ejecuta cuando arranca el hilo: crea el temporizador de la física. */
    void iniciar();

signals:
    void pelotaMovida(int id, double x, double y);
    void pelotaPerdida(int id);
    void sinPelotas();
    void proyectilMovido(int id, double x, double y);
    void proyectilEliminado(int id);
    void bloqueGolpeado(int fila, int columna, int golpesRestantes);
    void bloqueDestruido(int fila, int columna, int premio, double centroX, double centroY);
    void filaDesplazada(int fila, double desplazamiento);
    void reboteSonoro(int tipo);          // ver enum Rebote
    void nivelDespejado();
    void bombaExplotada(double x, double y);

public:
    enum Rebote { Pared = 0, Paleta = 1, Metal = 2, GolpeBloque = 3 };

    /** Avanza la simulación dt segundos. Es el corazón del motor (también se usa en pruebas). */
    void avanzar(double dt);

private slots:
    void alTemporizador();

private:
    void ejecutar(const std::function<void()> &orden, bool esperar);
    void limpiarInterno();
    void moverPelotas(double paso);
    void moverProyectiles(double paso);
    void publicarResultado(const ResultadoChoque &resultado);
    void detonarBomba(const ResultadoChoque &impacto);
    void publicarEstado();

    // --- Estado: solo lo toca el hilo de física ---
    Cola<Pelota *> pelotas;
    Cola<Proyectil *> proyectiles;
    MatrizBloques *matriz = nullptr;
    QRectF paleta;
    QRectF areaJuego;
    double rapidezBase = 0;
    bool pausado = true;
    bool huboPelotas = false;
    bool nivelAvisado = false;
    bool bombaArmada = false;
    bool escudoActivo = false;
    bool fuegoActivo = false;
    int contadorPasos = 0;

    QTimer *temporizador = nullptr;
    QElapsedTimer *reloj = nullptr;
};

#endif
