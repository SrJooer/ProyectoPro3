#ifndef MENUPRINCIPAL_H
#define MENUPRINCIPAL_H

#include <QWidget>

/** Pantalla de bienvenida: iniciar sesión, registrarse, ajustes o salir. */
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
};

#endif
