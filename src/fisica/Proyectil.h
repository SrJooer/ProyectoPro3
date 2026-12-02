#ifndef PROYECTIL_H
#define PROYECTIL_H

#include <QRectF>
#include <atomic>

/**
 * Proyectil del láser de la paleta: sube en línea recta y desaparece al
 * tocar un bloque o el techo. Igual que Pelota, solo guarda datos (sin gráficos).
 */
class Proyectil
{
public:
    static constexpr double ANCHO = 4;
    static constexpr double ALTO = 16;

    Proyectil(int id, double x, double y, double velocidadY);
    ~Proyectil();

    Proyectil(const Proyectil &) = delete;
    Proyectil &operator=(const Proyectil &) = delete;

    void mover(double dt) { posY += velY * dt; }
    QRectF rect() const { return QRectF(posX - ANCHO / 2, posY - ALTO / 2, ANCHO, ALTO); }

    int id() const { return identificador; }
    double x() const { return posX; }
    double y() const { return posY; }

    static int vivos() { return contador.load(); }

private:
    int identificador;
    double posX;
    double posY;
    double velY;

    static std::atomic<int> contador;
};

#endif
