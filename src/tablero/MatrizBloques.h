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
 * La cantidad de filas se decide al construir: 8 en el modo historia y 17 en el
 * modo libre. En el modo libre la matriz "baja": bajarUnaFila() rota los PUNTEROS
 * de las filas (cada fila baja un lugar y la última se recicla como fila nueva
 * arriba), así que bajar no copia ningún bloque.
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
    /** Modo libre: reserva "cantidadFilas" filas vacías; los bloques entran con bajarUnaFila(). */
    void construirVacia(int cantidadFilas, unsigned powerUpsPermitidos);
    /**
     * Modo libre: todas las filas bajan un lugar y entra una fila nueva arriba con los códigos
     * dados (0 vacío, 1 simple, 2 y 3 reforzado, 9 metálico). Devuelve true si un bloque
     * destruible quedó en la última fila (la línea de peligro): la partida termina.
     * Solo se llama con el motor de física en pausa y sincronizado.
     */
    bool bajarUnaFila(const int codigos[Const::COLUMNAS], double probabilidadPremio);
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
    /** Con "atravesar" (pelota de fuego) los bloques destruibles se rompen sin rebotar. */
    ResultadoChoque chocarPelota(Pelota &pelota, bool atravesar = false);
    ResultadoChoque chocarProyectil(const Proyectil &proyectil);
    void avanzarFilas(double dt);
    /** Bomba: destruye la celda y sus 8 vecinas (también metálicas). Devuelve cuántas destruyó. */
    int explotar(int fila, int columna, ResultadoChoque destruidos[9]);
    int numFilas() const { return filas; }
    double desplazamientoFila(int fila) const { return desplazamiento[fila]; }
    bool filaSeMueve(int fila) const { return velocidadFila[fila] != 0.0; }
    int restantes() const { return destruiblesRestantes; }

    /** Cuántos QGraphicsItem de bloques existen (debe ser 0 al cerrar). */
    static int itemsVivos() { return items; }

private:
    void liberarTodo();
    void reservarMemoria(int cantidadFilas);
    void crearItemGrafico(int fila, int columna, int tono = -1);
    void colocarItem(int fila, int columna);
    void prepararFilas(const Niveles::ConfiguracionNivel &nivel);
    int elegirPremio(unsigned powerUpsPermitidos, double probabilidad) const;
    ResultadoChoque aplicarGolpe(int fila, int columna);
    ResultadoChoque destruirBloque(int fila, int columna);
    QRectF rectCelda(int fila, int columna) const;
    static QRectF rectBase(int fila, int columna);

    QGraphicsScene *escena;
    Bloque **matriz = nullptr;
    int filas = Const::FILAS;               // cuántas filas se reservaron (8 en historia, 17 en libre)
    int filasGeneradas = 0;                 // modo libre: alterna el tono de verde de cada fila nueva
    int destruiblesRestantes = 0;
    unsigned powerUpsActivos = 0;

    double desplazamiento[Const::FILAS_MAX] = {};
    double velocidadFila[Const::FILAS_MAX] = {};
    double limiteIzquierdo[Const::FILAS_MAX] = {};
    double limiteDerecho[Const::FILAS_MAX] = {};
    double desplazamientoVisible[Const::FILAS_MAX] = {};   // copia del hilo principal (para dibujar)

    static int items;
};

#endif
