#ifndef BLOQUE_H
#define BLOQUE_H

class QGraphicsRectItem;

enum TipoBloque { VACIO, NORMAL, RESISTENTE, IRROMPIBLE };

class Bloque
{
public:
    Bloque();

    void configurar(TipoBloque nuevoTipo);
    bool rompible() const { return tipo == NORMAL || tipo == RESISTENTE; }
    bool golpear();
    void pintar();

    TipoBloque         tipo;
    int                golpes;
    QGraphicsRectItem* item;
};

#endif
