#ifndef MENUPRINCIPAL_H
#define MENUPRINCIPAL_H

#include <QWidget>

class QPushButton;

class MenuPrincipal : public QWidget
{
    Q_OBJECT

public:
    explicit MenuPrincipal(QWidget *parent = nullptr);

signals:
    void iniciarSesionPresionado();
    void registrarsePresionado();
    void ajustesPresionado();
    void salirPresionado();

private:
    QPushButton *crearBoton(const QString &texto, const QString &colorBase, const QString &colorHover, int ancho = 260, int alto = 54);
};

#endif