#ifndef PANTALLABASE_H
#define PANTALLABASE_H

#include "FondoDecorativo.h"

#include <QElapsedTimer>
#include <QWidget>

class QTimer;

/**
 * Clase base de todas las pantallas del menú. Su fondo es, en orden: el video de
 * Assets::VIDEO_MENU (FondoVideo), la imagen Assets::FONDO_MENU o las burbujas. Se adapta a cualquier tamaño de ventana
 * (pantalla completa incluida) y dibuja el fondo: la imagen Assets::FONDO_MENU si existe; si no, un fondo morado con burbujas
 * de colores que suben (animado solo mientras la pantalla está visible).
 * La imagen cubre toda la pantalla sin deformarse; las burbujas se escalan con Tema::escala().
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
    void resizeEvent(QResizeEvent *evento) override;

private:
    FondoDecorativo fondo;
    QTimer *animacion = nullptr;
    QElapsedTimer cronometro;
    bool usandoVideo = false;      // esta pantalla tiene "pedido" el video de fondo
};

#endif
