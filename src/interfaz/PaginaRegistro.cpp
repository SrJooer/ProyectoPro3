#include "PaginaRegistro.h"
#include "Constantes.h"
#include "GestorUsuarios.h"
#include "Tema.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

PaginaRegistro::PaginaRegistro(QWidget *parent)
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

    QPushButton *botonCrear = Tema::crearBoton(this, "CREAR CUENTA", Tema::AZUL, Tema::AZUL_CLARO, 300, 50, 18);
    QPushButton *botonVolver = Tema::crearBoton(this, "VOLVER", Tema::MORADO, Tema::MORADO_CLARO, 300, 46, 18);

    columna->addWidget(Tema::crearTitulo(this, "REGISTRARSE"));
    columna->addSpacing(Tema::px(14));
    columna->addWidget(campoUsuario, 0, Qt::AlignCenter);
    columna->addWidget(campoContrasena, 0, Qt::AlignCenter);
    columna->addWidget(etiquetaEstado, 0, Qt::AlignCenter);
    columna->addWidget(botonCrear, 0, Qt::AlignCenter);
    columna->addWidget(botonVolver, 0, Qt::AlignCenter);

    connect(botonCrear, &QPushButton::clicked, this, &PaginaRegistro::procesarRegistro);
    connect(campoContrasena, &QLineEdit::returnPressed, this, &PaginaRegistro::procesarRegistro);
    connect(botonVolver, &QPushButton::clicked, this, &PaginaRegistro::volverPresionado);
}

void PaginaRegistro::limpiarCampos()
{
    campoUsuario->clear();
    campoContrasena->clear();
    etiquetaEstado->clear();
}

void PaginaRegistro::mostrarEstado(const QString &texto, const QColor &color)
{
    etiquetaEstado->setStyleSheet(Tema::estiloMensaje(color));
    etiquetaEstado->setText(texto);
}

void PaginaRegistro::procesarRegistro()
{
    const QString nombre = campoUsuario->text().trimmed();
    const QString contrasena = campoContrasena->text().trimmed();

    if (nombre.isEmpty() || contrasena.isEmpty()) {
        mostrarEstado("Completa ambos campos.", Tema::ERROR_TEXTO);
        return;
    }
    // El archivo usa '|' como separador de campos, así que no se permite en los datos.
    if (nombre.contains('|') || contrasena.contains('|')) {
        mostrarEstado("No se permite el carácter '|'.", Tema::ERROR_TEXTO);
        return;
    }
    if (GestorUsuarios::existeUsuario(nombre)) {
        mostrarEstado("Ese usuario ya está registrado.", Tema::ERROR_TEXTO);
        return;
    }

    if (GestorUsuarios::registrarUsuario(nombre, contrasena)) {
        limpiarCampos();
        emit registroExitoso();
    } else {
        mostrarEstado("No se pudo guardar la cuenta.", Tema::ERROR_TEXTO);
    }
}
