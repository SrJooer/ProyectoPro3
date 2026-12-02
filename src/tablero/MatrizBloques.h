#ifndef MATRIZBLOQUES_H
#define MATRIZBLOQUES_H

#include "Bloque.h"
#include "Constantes.h"
#include "Niveles.h"

#include <QRectF>

class QGraphicsScene;
class Pelota;
class Proyectil;

/** Qué pasó cuando algo (pelota o proyectil) chocó con la matriz. */
struct ResultadoChoque {
    enum class Tipo {
        Ninguno,     // no hubo choque
        Metal,       // golpeó un bloque indestructible
        Danado,      // golpeó un reforzado y aún le quedan golpes
        Destruido    // el bloque desapareció
    };

    Tipo tipo = Tipo::Ninguno;
    int fila = -1;
    int columna = -1;
    int golpesRestantes = 0;
    int premio = -1;           // power-up que suelta (solo si fue destruido)
    double centroX = 0;
    double centroY = 0;
};

/**
 * Matriz dinámica de bloques con PUNTEROS DOBLES (requisito del proyecto).
 *
 *   Bloque** matriz  ->  [fila 0] -> Bloque Bloque Bloque ...
 *                        [fila 1] -> Bloque Bloque Bloque ...
 *                        ...
 * Se reserva con new (primero el arreglo de punteros y luego cada fila) y se
 * libera con delete[] en orden inverso. Cada bloque destruido libera SOLO su
 * objeto gráfico, sin tocar el resto de la matriz.
 *
 * Dos "mundos" conviven en esta clase:
 *   - Métodos de FÍSICA (chocarPelota, chocarProyectil, avanzarFilas): los usa
 *     únicamente el hilo de física y trabajan con los datos lógicos.
 *   - Métodos de VISTA (actualizarAspecto, liberarBloqueGrafico, colocarFila): los
 *     usa únicamente el hilo principal y trabajan con los QGraphicsItem.
 */
class MatrizBloques
{
public:
    explicit MatrizBloques(QGraphicsScene *escena);
    ~MatrizBloques();

    MatrizBloques(const MatrizBloques &) = delete;
    MatrizBloques &operator=(const MatrizBloques &) = delete;

    // ---- Construcción (hilo principal, con el motor detenido) ----------------
    void construir(const Niveles::ConfiguracionNivel &nivel, int variante);
    void construirDesdeEstado(const Niveles::ConfiguracionNivel &nivel,
                              const int tipos[Const::FILAS][Const::COLUMNAS],
                              const int golpes[Const::FILAS][Const::COLUMNAS]);
    void exportarEstado(int tipos[Const::FILAS][Const::COLUMNAS],
                        int golpes[Const::FILAS][Const::COLUMNAS]) const;

    // ---- Vista (hilo principal) ----------------------------------------------
    void actualizarAspecto(int fila, int columna, int golpesRestantes);
    void liberarBloqueGrafico(int fila, int columna);
    void colocarFila(int fila, double desplazamiento);
    TipoBloque tipoOriginalDe(int fila, int columna) const;

    // ---- Física (hilo de física) ---------------------------------------------
    ResultadoChoque chocarPelota(Pelota &pelota);
    ResultadoChoque chocarProyectil(const Proyectil &proyectil);
    void avanzarFilas(double dt);
    double desplazamientoFila(int fila) const { return desplazamiento[fila]; }
    bool filaSeMueve(int fila) const { return velocidadFila[fila] != 0.0; }
    int restantes() const { return destruiblesRestantes; }

    /** Cuántos QGraphicsItem de bloques existen (debe ser 0 al cerrar). */
    static int itemsVivos() { return items; }

private:
    void reservarMemoria();
    void liberarTodo();
    void crearItemGrafico(int fila, int columna);
    void prepararFilas(const Niveles::ConfiguracionNivel &nivel);
    int elegirPremio(unsigned powerUpsPermitidos) const;
    ResultadoChoque aplicarGolpe(int fila, int columna);
    QRectF rectCelda(int fila, int columna) const;
    static QRectF rectBase(int fila, int columna);

    QGraphicsScene *escena;
    Bloque **matriz = nullptr;
    int destruiblesRestantes = 0;
    unsigned powerUpsActivos = 0;

    double desplazamiento[Const::FILAS] = {};
    double velocidadFila[Const::FILAS] = {};
    double limiteIzquierdo[Const::FILAS] = {};
    double limiteDerecho[Const::FILAS] = {};

    static int items;
};

#endif
