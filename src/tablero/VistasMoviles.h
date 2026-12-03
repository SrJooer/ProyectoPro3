#ifndef VISTASMOVILES_H
#define VISTASMOVILES_H

class QGraphicsScene;
class Sprite;

/**
 * Dibujo de una pelota. La pelota REAL (posición y velocidad) vive en el hilo de
 * física; esta clase solo la muestra, y solo se toca desde el hilo principal.
 * Se dibuja con la imagen Assets::PELOTA si existe, o como un círculo por defecto.
 */
class VistaPelota
{
public:
    VistaPelota(int id, QGraphicsScene *escena);
    ~VistaPelota();

    VistaPelota(const VistaPelota &) = delete;
    VistaPelota &operator=(const VistaPelota &) = delete;

    int id() const { return identificador; }
    void colocar(double x, double y);
    /** Pelota de fuego: muestra u oculta un aura naranja detrás de la pelota. */
    void setFuego(bool activo);

    static int vivas() { return contador; }

private:
    int identificador;
    QGraphicsScene *escena;
    Sprite *circulo = nullptr;
    Sprite *aura = nullptr;     // hija del círculo: se mueve y se borra con él

    static int contador;
};

/** Dibujo de un proyectil láser (imagen Assets::LASER o un rectángulo fino). */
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
    Sprite *rectangulo = nullptr;

    static int contador;
};

#endif
