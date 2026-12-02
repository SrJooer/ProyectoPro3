#include "PaginaInicioSesion.h"
#include "Constantes.h"
#include "Tema.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

PaginaInicioSesion::PaginaInicioSesion(QWidget *parent)
    : PantallaBase(parent)
{

    auto *columna = new QVBoxLayout(this);
    columna->setAlignment(Qt::AlignCenter);
    columna->setSpacing(Tema::px(14));

    campoUsuario = new QLineEdit(this);
    campoUsuario->setPlaceholderText("Usuario");
    campoUsuario->setFixedSize(Tema::px(300), Tema::px(48));
    campoUsuario->setStyleSheet(Tema::estiloCampoTexto());

    campoContrasena = new QLineEdit(this);
    campoContrasena->setPlaceholderText("Contraseña");
    campoContrasena->setEchoMode(QLineEdit::Password);
    campoContrasena->setFixedSize(Tema::px(300), Tema::px(48));
    campoContrasena->setStyleSheet(Tema::estiloCampoTexto());

    etiquetaEstado = new QLabel(this);
    etiquetaEstado->setAlignment(Qt::AlignCenter);
    etiquetaEstado->setFixedWidth(Tema::px(340));
    etiquetaEstado->setWordWrap(true);
    etiquetaEstado->setStyleSheet(Tema::estiloMensaje(Tema::ERROR_TEXTO));

    QPushButton *botonEntrar = Tema::crearBoton(this, "ENTRAR", Tema::ROSA, Tema::ROSA_CLARO, 300, 50, 18);
    QPushButton *botonVolver = Tema::crearBoton(this, "VOLVER", Tema::MORADO, Tema::MORADO_CLARO, 300, 46, 18);

    columna->addWidget(Tema::crearTitulo(this, "INICIAR SESIÓN"));
    columna->addSpacing(Tema::px(14));
    columna->addWidget(campoUsuario, 0, Qt::AlignCenter);
    columna->addWidget(campoContrasena, 0, Qt::AlignCenter);
    columna->addWidget(etiquetaEstado, 0, Qt::AlignCenter);
    columna->addWidget(botonEntrar, 0, Qt::AlignCenter);
    columna->addWidget(botonVolver, 0, Qt::AlignCenter);

    connect(botonEntrar, &QPushButton::clicked, this, &PaginaInicioSesion::procesarInicioSesion);
    connect(campoContrasena, &QLineEdit::returnPressed, this, &PaginaInicioSesion::procesarInicioSesion);
    connect(botonVolver, &QPushButton::clicked, this, &PaginaInicioSesion::volverPresionado);
}

void PaginaInicioSesion::limpiarCampos()
{
    campoUsuario->clear();
    campoContrasena->clear();
    etiquetaEstado->clear();
}

void PaginaInicioSesion::procesarInicioSesion()
{
    const QString nombre = campoUsuario->text().trimmed();
    const QString contrasena = campoContrasena->text().trimmed();

    if (nombre.isEmpty() || contrasena.isEmpty()) {
        etiquetaEstado->setText("Completa ambos campos.");
        return;
    }

    Usuario encontrado;
    if (GestorUsuarios::validarLogin(nombre, contrasena, encontrado)) {
        limpiarCampos();
        emit inicioSesionExitoso(encontrado);
    } else {
        etiquetaEstado->setText("Usuario o contraseña incorrectos.");
    }
}
