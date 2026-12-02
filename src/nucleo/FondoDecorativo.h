#ifndef FONDODECORATIVO_H
#define FONDODECORATIVO_H

#include <QColor>
#include <QSizeF>

class QPainter;

/**
 * Fondo animado por defecto: burbujas de colores que suben despacio. Se usa en las
 * pantallas y en el juego cuando NO hay una imagen de fondo en Assets.h.
 * Solo dibuja; quien lo usa decide cuándo llamar a avanzar() y a dibujar().
 */
class FondoDecorativo
{
public:
    FondoDecorativo(int cantidad, const QSizeF &tamano, int opacidad = 70);

    /** Cambia el área donde flotan las burbujas. */
    void redimensionar(const QSizeF &tamano);
    /** Mueve las burbujas dt segundos. */
    void avanzar(double dt);
    void dibujar(QPainter *pintor) const;

private:
    struct Burbuja {
        double x = 0;
        double y = 0;
        double radio = 0;
        double velocidad = 0;    // píxeles por segundo hacia arriba
        double fase = 0;         // para el balanceo a los lados
        QColor color;
    };
    static constexpr int MAXIMO = 24;

    void reiniciar(Burbuja &burbuja, bool desdeAbajo);

    Burbuja burbujas[MAXIMO];
    int cantidadBurbujas;
    QSizeF area;
    double tiempo = 0;
};

#endif
