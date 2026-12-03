#ifndef PELOTA_H
#define PELOTA_H

#include <QRectF>
#include <atomic>

/**
 * Pelota: solo MATEMÁTICA (posición y vector velocidad). No dibuja nada.
 * Por eso puede vivir y actualizarse dentro del hilo de física sin tocar la
 * interfaz gráfica; la pantalla recibe su posición mediante señales.
 *
 * Física vectorial usada:
 *   - Movimiento:  p = p + v * dt
 *   - Reflexión:   v' = v - 2 (v·n) n      (n = normal de la superficie)
 *   - Rapidez constante: tras cada rebote se normaliza |v| a "rapidez".
 */
class Pelota
{
public:
    Pelota(int id, double x, double y, double rapidezInicial);
    ~Pelota();

    Pelota(const Pelota &) = delete;
    Pelota &operator=(const Pelota &) = delete;

    void lanzar(double anguloRad);          // 0 = recto hacia arriba; positivo = hacia la derecha
    void mover(double dt);
    void girar(double anguloRad);           // rota el vector velocidad (se usa en la pelota extra)
    void fijarRapidez(double nuevaRapidez); // cambia |v| manteniendo la dirección

    bool rebotarParedes(const QRectF &area);   // true si rebotó; si cae por abajo, viva = false
    bool rebotarPaleta(const QRectF &paleta);  // el ángulo depende del punto de impacto
    bool colisionarRect(const QRectF &rect);   // círculo contra rectángulo (bloques)
    bool tocaRect(const QRectF &rect) const;   // solo detecta el contacto, sin rebotar (pelota de fuego)
    bool rebotarEscudo(double yEscudo);        // piso temporal: la devuelve hacia arriba

    int id() const { return identificador; }
    double x() const { return posX; }
    double y() const { return posY; }
    double vx() const { return velX; }
    double vy() const { return velY; }
    double radio() const { return radioPelota; }
    bool estaViva() const { return viva; }

    /** Cuántas pelotas existen en memoria (para comprobar que no hay fugas). */
    static int vivas() { return contador.load(); }

private:
    void reflejar(double normalX, double normalY);
    void normalizar();
    void evitarTrayectoriaHorizontal();

    int identificador;
    double posX, posY;
    double velX = 0, velY = 0;
    double radioPelota;
    double rapidez;
    bool viva = true;

    static std::atomic<int> contador;
};

#endif
