#ifndef MODOLIBRE_H
#define MODOLIBRE_H

#include "Constantes.h"

/** Lo que pasó en un cuadro del modo libre y que la Partida debe atender. */
struct EventosModoLibre {
    bool bajarFila = false;          // se cumplió el intervalo: entra una fila nueva arriba
    bool soltarPremio = false;       // lluvia del modo caos: cae un power-up del cielo
    bool terminaCaos = false;        // se acabó un caos temporal
};

/** Lo que cambió al contar una bajada. */
struct ResultadoBajada {
    bool subeOleada = false;
    bool empiezaCaos = false;        // la oleada llegó al caos permanente
};

/**
 * Reglas del MODO LIBRE, separadas de la Partida y sin nada gráfico ni de hilos
 * (solo números), así se pueden leer y probar por separado.
 *
 *  - Bajada: cada cierto tiempo entra una fila nueva arriba y las demás bajan.
 *    El intervalo empieza en 12 s y se acorta 1 s por oleada (mínimo 5 s).
 *  - Oleadas: cada 5 bajadas sube la oleada; con ella aumentan la velocidad de la
 *    pelota y la dificultad de las filas nuevas (reforzados, triples, metálicos).
 *  - Combo: cada 5 bloques rotos sin tocar la paleta sube el multiplicador (máx. x4).
 *  - Medidor de caos: se llena rompiendo bloques. Lleno => 20 s de MODO CAOS.
 *    Desde la oleada 8 el caos ya no termina.
 */
class ModoLibre
{
public:
    void reiniciar();

    /** Avanza el reloj del modo libre. Con "bajadaCongelada" (power-up) la bajada no avanza. */
    EventosModoLibre avanzar(double dt, bool bajadaCongelada);

    /** Cuenta una fila que bajó. */
    ResultadoBajada contarBajada();

    /** Cuenta un bloque roto (combo y medidor). Devuelve true si con él empieza el modo caos. */
    bool registrarBloqueDestruido();
    void registrarRebotePaleta() { combo = 0; }
    void registrarVidaPerdida() { combo = 0; }

    /** Llena "codigos" con una fila nueva según la oleada: 0 vacío, 1 simple, 2/3 reforzado, 9 metálico. */
    void generarFila(int codigos[Const::COLUMNAS]) const;

    // ---- Consultas ------------------------------------------------------------
    int oleada() const { return oleadaActual; }
    int multiplicadorCombo() const;
    int bloquesEnCombo() const { return combo; }
    double rapidez() const;
    double intervaloBajada() const;
    double segundosParaBajar() const { return intervaloBajada() - tiempoDesdeBajada; }
    double probabilidadPremio() const;
    double factorDuracionEfectos() const;
    bool enCaos() const { return caosPermanente || caosRestante > 0; }
    bool esCaosPermanente() const { return caosPermanente; }
    /** 0..1: cuánto se llenó el medidor (o cuánto le queda al caos temporal). */
    double llenadoCaos() const;

private:
    int oleadaActual = 1;
    int bajadas = 0;
    double tiempoDesdeBajada = 0;

    int combo = 0;

    int medidorCaos = 0;
    int umbralCaos = Const::UMBRAL_CAOS_INICIAL;
    double caosRestante = 0;
    bool caosPermanente = false;
    double tiempoLluvia = 0;
};

#endif
