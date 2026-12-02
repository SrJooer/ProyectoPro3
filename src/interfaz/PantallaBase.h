#ifndef PANTALLABASE_H
#define PANTALLABASE_H

#include "FondoDecorativo.h"

#include <QElapsedTimer>
#include <QWidget>

class QTimer;

/**
 * Clase base de todas las pantallas del menú. Se encarga del tamaño de la ventana y
 * del fondo: la imagen Assets::FONDO_MENU si existe; si no, un fondo morado con burbujas
 * de colores que suben (animado solo mientras la pantalla está visible).
 * Las pantallas hijas solo agregan sus botones y textos.
 */
class PantallaBase : public QWidget
{
    Q_OBJECT

public:
    explicit PantallaBase(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *evento) override;
    void showEvent(QShowEvent *evento) override;
    void hideEvent(QHideEvent *evento) override;

private:
    FondoDecorativo fondo;
    QTimer *animacion = nullptr;
    QElapsedTimer cronometro;
};

#endif
