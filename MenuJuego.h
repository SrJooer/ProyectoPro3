#ifndef MENUJUEGO_H
#define MENUJUEGO_H

#include <QWidget>
#include "GestorUsuarios.h"

class QLabel;
class QPushButton;

class MenuJuego : public QWidget
{
    Q_OBJECT

public:
    explicit MenuJuego(QWidget *parent = nullptr);
    void establecerUsuario(const Usuario &usuario);

signals:
    void jugarPresionado();
    void rankingPresionado();
    void tutorialPresionado();
    void cerrarSesionPresionado();
    void ajustesPresionado();

private:
    QPushButton *crearBoton(const QString &texto, const QString &colorBase, const QString &colorHover, int ancho = 260, int alto = 50);

    QLabel *lblBienvenida = nullptr;
    QLabel *lblRecord = nullptr;
};

#endif