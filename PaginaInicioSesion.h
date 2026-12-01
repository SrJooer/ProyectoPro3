#ifndef PAGINAINICIOSESION_H
#define PAGINAINICIOSESION_H

#include <QWidget>
#include "GestorUsuarios.h"

class QLabel;
class QLineEdit;
class QPushButton;

class PaginaInicioSesion : public QWidget
{
    Q_OBJECT

public:
    explicit PaginaInicioSesion(QWidget *parent = nullptr);
    void limpiarCampos();

signals:
    void inicioSesionExitoso(const Usuario &usuario);
    void volverPresionado();

private slots:
    void procesarInicioSesion();

private:
    QPushButton *crearBoton(const QString &texto, const QString &colorBase, const QString &colorHover, int ancho = 260, int alto = 48);

    QLineEdit *txtUsername = nullptr;
    QLineEdit *txtContrasena = nullptr;
    QLabel *lblEstado = nullptr;
};

#endif