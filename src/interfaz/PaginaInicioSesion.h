#ifndef PAGINAINICIOSESION_H
#define PAGINAINICIOSESION_H

#include "GestorUsuarios.h"

#include "PantallaBase.h"

class QLabel;
class QLineEdit;

/** Formulario de inicio de sesión. Valida las credenciales con GestorUsuarios. */
class PaginaInicioSesion : public PantallaBase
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
    QLineEdit *campoUsuario = nullptr;
    QLineEdit *campoContrasena = nullptr;
    QLabel *etiquetaEstado = nullptr;
};

#endif
