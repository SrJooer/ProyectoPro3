#include "MatrizBloques.h"
#include "Constantes.h"
#include "Pelota.h"
#include "Presets.h"

#include <QBrush>
#include <QDebug>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QPen>

#include <algorithm>
#include <cmath>
#include <limits>

int MatrizBloques::items = 0;

MatrizBloques::MatrizBloques(QGraphicsScene *esc)
    : escena(esc)
    , matriz(nullptr)
    , filas(0)
    , columnas(0)
    , rompibles(0)
{
}

MatrizBloques::~MatrizBloques()
{
    liberar();
}

void MatrizBloques::liberar()
{
    if (!matriz)
        return;

    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            Bloque &b = matriz[i][j];
            if (b.item) {
                escena->removeItem(b.item);
                delete b.item;
                b.item = nullptr;
                --items;
            }
        }
        delete[] matriz[i];
        matriz[i] = nullptr;
    }
    delete[] matriz;
    matriz = nullptr;
    filas = columnas = rompibles = 0;
}

void MatrizBloques::construir(int preset)
{
    liberar();

    filas = Const::FILAS;
    columnas = Const::COLUMNAS;

    matriz = new Bloque *[filas];
    for (int i = 0; i < filas; ++i)
        matriz[i] = new Bloque[columnas];

    for (int i = 0; i < filas; ++i) {
        for (int j = 0; j < columnas; ++j) {
            Bloque &b = matriz[i][j];
            b.configurar(static_cast<TipoBloque>(Presets::DATOS[preset][i][j]));
            if (b.tipo == VACIO)
                continue;

            b.item = new QGraphicsRectItem(rectCelda(i, j));
            b.item->setPen(Qt::NoPen);
            b.pintar();
            escena->addItem(b.item);
            ++items;
            if (b.rompible())
                ++rompibles;
        }
    }
    qDebug() << "Preset" << preset + 1 << "cargado:" << rompibles << "bloques rompibles";
}

void MatrizBloques::destruirBloque(int i, int j)
{
    Bloque &b = matriz[i][j];
    if (b.item) {
        escena->removeItem(b.item);
        delete b.item;
        b.item = nullptr;
        --items;
    }
    b.configurar(VACIO);
    --rompibles;
    qDebug() << "matriz[" << i << "][" << j << "] liberado | quedan" << rompibles;
}

QRectF MatrizBloques::rectCelda(int i, int j) const
{
    return QRectF(Const::GRILLA_X + j * (Const::BLOQUE_ANCHO + Const::BLOQUE_SEP),
                  Const::GRILLA_Y + i * (Const::BLOQUE_ALTO + Const::BLOQUE_SEP),
                  Const::BLOQUE_ANCHO,
                  Const::BLOQUE_ALTO);
}

bool MatrizBloques::procesarColision(Pelota &p)
{
    if (!matriz)
        return false;

    const double paso_x = Const::BLOQUE_ANCHO + Const::BLOQUE_SEP;
    const double paso_y = Const::BLOQUE_ALTO + Const::BLOQUE_SEP;
    int c0 = static_cast<int>(std::floor((p.x() - p.radio() - Const::GRILLA_X) / paso_x));
    int c1 = static_cast<int>(std::floor((p.x() + p.radio() - Const::GRILLA_X) / paso_x));
    int f0 = static_cast<int>(std::floor((p.y() - p.radio() - Const::GRILLA_Y) / paso_y));
    int f1 = static_cast<int>(std::floor((p.y() + p.radio() - Const::GRILLA_Y) / paso_y));
    if (c1 < 0 || c0 >= columnas || f1 < 0 || f0 >= filas)
        return false;
    c0 = std::max(c0, 0);
    c1 = std::min(c1, columnas - 1);
    f0 = std::max(f0, 0);
    f1 = std::min(f1, filas - 1);

    int fila = -1, columna = -1;
    double menor = std::numeric_limits<double>::max();
    for (int i = f0; i <= f1; ++i) {
        for (int j = c0; j <= c1; ++j) {
            if (matriz[i][j].tipo == VACIO)
                continue;
            const QRectF r = rectCelda(i, j);
            const double dx = p.x() - std::clamp(p.x(), r.left(), r.right());
            const double dy = p.y() - std::clamp(p.y(), r.top(), r.bottom());
            const double d2 = dx * dx + dy * dy;
            if (d2 < menor) {
                menor = d2;
                fila = i;
                columna = j;
            }
        }
    }
    if (fila < 0 || !p.colisionarRect(rectCelda(fila, columna)))
        return false;

    Bloque &b = matriz[fila][columna];
    if (!b.rompible())
        return false;

    if (b.golpear())
        destruirBloque(fila, columna);
    else
        b.pintar();
    return true;
}
