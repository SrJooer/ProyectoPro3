#ifndef PARTIDA_H
#define PARTIDA_H

#include "Cola.h"
#include "GestorEfectos.h"
#include "GestorPartidas.h"
#include "ModoLibre.h"
#include "Niveles.h"
#include "PowerUp.h"

#include <QElapsedTimer>
#include <QObject>

class GestorAudio;
class Hud;
class MatrizBloques;
class MotorFisica;
class Paleta;
class QGraphicsLineItem;
class QGraphicsRectItem;
class QGraphicsScene;
class QThread;
class QTimer;
class VistaPelota;
class VistaProyectil;

/**
 * Las REGLAS del juego: vidas, puntos, cronómetro, niveles, power-ups y el
 * paso de un estado a otro (esperando, jugando, pausa, nivel completado...).
 *
 * Es el "director": crea la matriz, la paleta y el motor de física (que corre
 * en un hilo aparte), escucha sus señales y decide qué hacer. No lee el teclado
 * (eso lo hace Juego) ni dibuja textos (eso lo hace Hud).
 *
 * Dos modos de juego:
 *   - Historia: los 3 niveles, con tiempo límite.
 *   - Libre   : sin tiempo; la matriz baja cada cierto tiempo y la partida termina al
 *               perder las 3 vidas o si un bloque llega a la línea de peligro. Sus reglas
 *               (oleadas, combo, caos) están en ModoLibre; aquí solo se aplican.
 *
 * Reparto de hilos:
 *   - Hilo principal  : esta clase, los gráficos, los power-ups que caen (QTimer).
 *   - Hilo de física  : MotorFisica (pelotas, láser, colisiones, filas móviles).
 */
class Partida : public QObject, public ReceptorPowerUps
{
    Q_OBJECT

public:
    enum class Estado { Inactiva, Esperando, Jugando, Pausa, NivelCompletado, Derrota, Victoria };

    Partida(QGraphicsScene *escena, Hud *hud, GestorAudio *audio, QObject *parent = nullptr);
    ~Partida() override;

    // ---- Control de la partida ----------------------------------------------
    void iniciarNivel(int numeroNivel, int puntosAcumulados, int vidas, int variante = -1);
    void continuarPartida(const PartidaGuardada &guardada);
    void iniciarModoLibre();
    void reiniciarNivel();
    /** Modo libre: si el jugador sale a mitad de partida, su puntaje igual entra al ranking. */
    void abandonar();
    void detener();                       // libera todo (al volver al menú)
    void accionPrincipal();               // lanzar pelota / disparar láser / pasar de nivel
    void alternarPausa();
    PartidaGuardada capturarEstado();

    // ---- Entrada de la paleta -------------------------------------------------
    void moverPaletaIzquierda(bool activa);
    void moverPaletaDerecha(bool activa);
    void seguirRaton(double xEscena);

    Estado estado() const { return estadoActual; }
    int nivel() const { return nivelActual; }
    bool esModoLibre() const { return modoLibre; }

    // ---- ReceptorPowerUps (lo llaman los power-ups al ser atrapados) ----------
    void activarEfectoTemporal(TipoPowerUp tipo) override;
    void agregarPelotasExtra(int cantidad) override;
    void sumarVida() override;
    void armarBomba() override;

signals:
    void menuSolicitado(Partida::Estado estado, const QString &titulo, const QString &detalle);
    void menuOcultado();
    void nivelCompletado(int nivel, int puntos, int segundosUsados);
    void juegoCompletado(int puntos, int segundosUsados);
    void partidaPerdida(int nivel, int puntos, int segundosUsados);
    void modoLibreTerminado(int puntos, int segundosJugados, int oleada);

private slots:
    void actualizar();

    // Señales del hilo de física (llegan al hilo principal).
    void alMoverPelota(int id, double x, double y);
    void alPerderPelota(int id);
    void alQuedarseSinPelotas();
    void alMoverProyectil(int id, double x, double y);
    void alEliminarProyectil(int id);
    void alGolpearBloque(int fila, int columna, int golpesRestantes);
    void alDestruirBloque(int fila, int columna, int premio, double centroX, double centroY);
    void alDesplazarFila(int fila, double desplazamiento);
    void alRebotar(int tipoRebote);
    void alDespejarNivel();
    void alExplotarBomba(double x, double y);

private:
    // Ciclo de vida de un nivel
    void limpiarNivel();
    void reiniciarMotor();
    void prepararPelotaPegada();
    void lanzarPelota();
    void dispararLaser();
    void terminarNivelConExito();
    void terminarPartida(const QString &titulo);

    // Modo libre
    void prepararModo(bool libre);
    void actualizarModoLibre(double dt);
    void bajarFilas(int cantidad, bool cuentaParaOleada);
    void entrarCaos();
    void salirCaos();
    void soltarPremioDelCielo();
    void registrarModoLibre();
    TipoPowerUp premioAlAzar(bool sinVidaExtra) const;

    // Vistas y power-ups
    VistaPelota *buscarVistaPelota(int id) const;
    void crearVistaPelota(int id);
    void quitarVistaPelota(int id);
    VistaProyectil *buscarVistaProyectil(int id) const;
    void quitarVistaProyectil(int id);
    void vaciarVistasProyectiles();
    void vaciarVistasYPowerUps();
    void moverPowerUps(double dt);
    void atrapar(PowerUp *powerUp);

    // Reglas
    void sumarPuntos(int puntosBase);
    void aplicarEfectos();
    void actualizarRapidez();
    void refrescarHud();
    void sonido(int efecto) const;
    QString textoEfectos() const;
    double duracionDe(TipoPowerUp tipo) const;
    int elegirVariante(const Niveles::ConfiguracionNivel &configuracion, int numeroNivel);
    int reservarId() { return siguienteId++; }

    QGraphicsScene *escena;
    Hud *hud;
    GestorAudio *audio;

    Paleta *paleta = nullptr;
    MatrizBloques *matriz = nullptr;
    QThread *hiloFisica = nullptr;
    MotorFisica *motor = nullptr;
    QTimer *temporizador = nullptr;
    QElapsedTimer reloj;

    // Colas (hechas a mano) con lo que se ve en pantalla
    Cola<VistaPelota *> vistasPelotas;
    Cola<VistaProyectil *> vistasProyectiles;
    Cola<PowerUp *> powerUpsCayendo;
    GestorEfectos efectos;                  // pila de efectos temporales
    VistaPelota *pelotaPegada = nullptr;    // la pelota que espera sobre la paleta

    Estado estadoActual = Estado::Inactiva;
    Estado estadoAntesDePausa = Estado::Esperando;
    bool nivelActivo = false;               // false = se ignoran las señales atrasadas del motor

    int nivelActual = 1;
    int varianteActual = 0;
    int ultimaVariante[Niveles::TOTAL] = {-1, -1, -1};
    int vidas = Const::VIDAS_INICIALES;
    int puntos = 0;
    int puntosAlEmpezarNivel = 0;
    double segundosRestantes = 0;
    double segundosUsados = 0;
    double segundosDeJuego = 0;             // tiempo con la pelota en juego (para acelerar)
    double enfriamientoLaser = 0;
    double rapidezActual = 0;
    int siguienteId = 1;
    bool bombaLista = false;                // hay una bomba esperando el próximo bloque

    // Modo libre
    bool modoLibre = false;
    ModoLibre libre;
    bool puntajeRegistrado = false;         // para no registrar dos veces la misma partida
    double faseCaos = 0;                    // para el latido del tinte del caos
    QGraphicsLineItem *lineaPeligro = nullptr;
    QGraphicsLineItem *lineaEscudo = nullptr;
    QGraphicsRectItem *veloCaos = nullptr;

    // Última información enviada al HUD (para actualizarlo solo cuando cambia)
    int hudVidas = -1, hudPuntos = -1, hudSegundos = -1, hudMultiplicador = -1, hudNivel = -1;
    int hudOleada = -1, hudCombo = -1;
};

#endif
