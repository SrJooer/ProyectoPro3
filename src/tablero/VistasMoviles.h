#ifndef VISTASMOVILES_H
#define VISTASMOVILES_H

class QGraphicsEllipseItem;
class QGraphicsLineItem;
class QGraphicsRectItem;
class QGraphicsScene;

/**
 * Dibujo de una pelota (círculo + línea del vector velocidad). La pelota REAL
 * (posición y velocidad) vive en el hilo de física; esta clase solo la muestra,
 * y solo se toca desde el hilo principal.
 */
class VistaPelota
{
public:
    VistaPelota(int id, QGraphicsScene *escena);
    ~VistaPelota();

    VistaPelota(const VistaPelota &) = delete;
    VistaPelota &operator=(const VistaPelota &) = delete;

    int id() const { return identificador; }
    void colocar(double x, double y, double vx, double vy);
    void mostrarVector(bool visible);

    static int vivas() { return contador; }

private:
    int identificador;
    QGraphicsScene *escena;
    QGraphicsEllipseItem *circulo = nullptr;
    QGraphicsLineItem *lineaVector = nullptr;

    static int contador;
};

/** Dibujo de un proyectil láser (rectángulo fino). */
class VistaProyectil
{
public:
    VistaProyectil(int id, QGraphicsScene *escena);
    ~VistaProyectil();

    VistaProyectil(const VistaProyectil &) = delete;
    VistaProyectil &operator=(const VistaProyectil &) = delete;

    int id() const { return identificador; }
    void colocar(double x, double y);

    static int vivos() { return contador; }

private:
    int identificador;
    QGraphicsScene *escena;
    QGraphicsRectItem *rectangulo = nullptr;

    static int contador;
};

#endif
