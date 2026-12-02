#ifndef PALETA_H
#define PALETA_H

#include <QRectF>

class QGraphicsRectItem;
class QGraphicsScene;

/**
 * La paleta del jugador. Vive en el hilo principal (es un objeto gráfico):
 * se mueve con el teclado (flechas / A-D) o siguiendo al ratón.
 */
class Paleta
{
public:
    explicit Paleta(QGraphicsScene *escena);
    ~Paleta();

    Paleta(const Paleta &) = delete;
    Paleta &operator=(const Paleta &) = delete;

    void mover(double dt);                       // avanza según las teclas pulsadas
    void ordenarIzquierda(bool activa) { moviendoIzquierda = activa; }
    void ordenarDerecha(bool activa) { moviendoDerecha = activa; }
    void centrarEn(double centroX);              // ratón o reposición; respeta los bordes
    void fijarAncho(double nuevoAncho);          // power-ups de alargar / reducir

    QRectF rect() const;
    double centroX() const { return posicionX + ancho / 2.0; }
    double anchoActual() const { return ancho; }
    double arriba() const;

private:
    QGraphicsScene *escena;
    QGraphicsRectItem *item = nullptr;
    double posicionX = 0;
    double ancho;
    bool moviendoIzquierda = false;
    bool moviendoDerecha = false;
};

#endif
