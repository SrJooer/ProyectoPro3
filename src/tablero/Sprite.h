#ifndef SPRITE_H
#define SPRITE_H

#include <QColor>
#include <QGraphicsItem>
#include <QPixmap>
#include <QRectF>

/**
 * Objeto dibujable del juego (bloque, pelota, paleta, power-up, láser).
 *
 * Tiene DOS aspectos:
 *   1) Con imagen: si existe el archivo indicado en Assets.h, se dibuja esa imagen estirada al tamaño del objeto.
 *   2) Por defecto: una forma de color (rectángulo redondeado o círculo) con un pequeño brillo.
 * Si la imagen no existe, simplemente se queda con el aspecto por defecto.
 *
 * Es un QGraphicsItem: se agrega a la escena y se mueve con setPos() como cualquier otro.
 * Solo se usa desde el hilo principal.
 */
class Sprite : public QGraphicsItem
{
public:
    enum class Forma {
        Rectangulo,
        Redondeado,   // esquinas redondeadas
        Circulo
    };

    Sprite(const QRectF &area, Forma forma, const QColor &relleno, QGraphicsItem *padre = nullptr);

    /** Cambia el color del aspecto por defecto. */
    void setRelleno(const QColor &color);
    void setBorde(const QColor &color, double grosor);
    void setRadioEsquinas(double radio);
    /** Cambia el tamaño (por ejemplo la paleta al alargarse). */
    void setArea(const QRectF &nuevaArea);

    /**
     * Usa la imagen de esa dirección de Assets.h. Si no existe (o es nullptr) vuelve al
     * aspecto por defecto. Devuelve true si ahora se dibuja con imagen.
     */
    bool setImagen(const char *direccion);
    bool tieneImagen() const { return !imagen.isNull(); }

    QRectF boundingRect() const override;
    void paint(QPainter *pintor, const QStyleOptionGraphicsItem *opciones, QWidget *widget = nullptr) override;

private:
    void dibujarPorDefecto(QPainter *pintor) const;

    QRectF area;
    Forma forma;
    QColor colorRelleno;
    QColor colorBorde;
    double grosorBorde = 0;
    double radioEsquinas;
    QPixmap imagen;
};

#endif
