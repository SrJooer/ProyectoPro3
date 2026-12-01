#include "PaginaRegistro.h"
#include "Constantes.h"
#include "GestorUsuarios.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

PaginaRegistro::PaginaRegistro(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(Const::ANCHO, Const::ALTO);
    setStyleSheet("background-color: #0D0D1A;");

    auto *layoutPrincipal = new QVBoxLayout(this);
    layoutPrincipal->setAlignment(Qt::AlignCenter);
    layoutPrincipal->setSpacing(14);

    auto *titulo = new QLabel("REGISTRARSE", this);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet(
        "color: #FFD2A8;"
        "font-family: 'Consolas';"
        "font-size: 36px;"
        "font-weight: bold;"
        "letter-spacing: 3px;"
        "margin-bottom: 18px;"
        );

    const QString estiloInput =
        "QLineEdit {"
        "   background-color: #161A2E;"
        "   color: #FFFFFF;"
        "   font-family: 'Consolas';"
        "   font-size: 17px;"
        "   padding: 10px 14px;"
        "   border: 2px solid #4A4E69;"
        "   border-radius: 8px;"
        "}"
        "QLineEdit:focus {"
        "   border: 2px solid #FFD2A8;"
        "}";

    txtUsername = new QLineEdit(this);
    txtUsername->setPlaceholderText("Username");
    txtUsername->setFixedSize(300, 48);
    txtUsername->setStyleSheet(estiloInput);

    txtContrasena = new QLineEdit(this);
    txtContrasena->setPlaceholderText("Contraseña");
    txtContrasena->setEchoMode(QLineEdit::Password);
    txtContrasena->setFixedSize(300, 48);
    txtContrasena->setStyleSheet(estiloInput);

    lblEstado = new QLabel("", this);
    lblEstado->setAlignment(Qt::AlignCenter);
    lblEstado->setFixedWidth(340);
    lblEstado->setWordWrap(true);
    lblEstado->setStyleSheet(
        "color: #FF6B6B;"
        "font-family: 'Consolas';"
        "font-size: 14px;"
        );

    QPushButton *btnCrear = crearBoton("CREAR CUENTA", "#1D3557", "#2B4C7E", 300, 50);
    QPushButton *btnVolver = crearBoton("VOLVER", "#2B2D42", "#4A4E69", 300, 46);

    layoutPrincipal->addWidget(titulo);
    layoutPrincipal->addWidget(txtUsername, 0, Qt::AlignCenter);
    layoutPrincipal->addWidget(txtContrasena, 0, Qt::AlignCenter);
    layoutPrincipal->addWidget(lblEstado, 0, Qt::AlignCenter);
    layoutPrincipal->addSpacing(6);
    layoutPrincipal->addWidget(btnCrear, 0, Qt::AlignCenter);
    layoutPrincipal->addWidget(btnVolver, 0, Qt::AlignCenter);

    connect(btnCrear, &QPushButton::clicked, this, &PaginaRegistro::procesarRegistro);
    connect(txtContrasena, &QLineEdit::returnPressed, this, &PaginaRegistro::procesarRegistro);
    connect(btnVolver, &QPushButton::clicked, this, &PaginaRegistro::volverPresionado);
}

void PaginaRegistro::limpiarCampos()
{
    txtUsername->clear();
    txtContrasena->clear();
    lblEstado->clear();
}

void PaginaRegistro::procesarRegistro()
{
    const QString user = txtUsername->text().trimmed();
    const QString pass = txtContrasena->text().trimmed();

    if (user.isEmpty() || pass.isEmpty()) {
        lblEstado->setStyleSheet("color: #FF6B6B; font-family: 'Consolas'; font-size: 14px;");
        lblEstado->setText("Completa ambos campos.");
        return;
    }

    if (user.contains('|') || pass.contains('|')) {
        lblEstado->setStyleSheet("color: #FF6B6B; font-family: 'Consolas'; font-size: 14px;");
        lblEstado->setText("No se permite el carácter '|'.");
        return;
    }

    if (GestorUsuarios::existeUsuario(user)) {
        lblEstado->setStyleSheet("color: #FF6B6B; font-family: 'Consolas'; font-size: 14px;");
        lblEstado->setText("Ese username ya está registrado.");
        return;
    }

    if (GestorUsuarios::registrarUsuario(user, pass, 0)) {
        lblEstado->setStyleSheet("color: #80ED99; font-family: 'Consolas'; font-size: 14px;");
        lblEstado->setText("Cuenta creada correctamente.");
        txtUsername->clear();
        txtContrasena->clear();
        emit registroExitoso();
    } else {
        lblEstado->setStyleSheet("color: #FF6B6B; font-family: 'Consolas'; font-size: 14px;");
        lblEstado->setText("Error al guardar en usuarios.txt.");
    }
}

QPushButton *PaginaRegistro::crearBoton(const QString &texto, const QString &colorBase, const QString &colorHover, int ancho, int alto)
{
    auto *btn = new QPushButton(texto, this);
    btn->setFixedSize(ancho, alto);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet(QString(
                           "QPushButton {"
                           "   background-color: %1;"
                           "   color: #FFFFFF;"
                           "   font-family: 'Consolas';"
                           "   font-size: 18px;"
                           "   font-weight: bold;"
                           "   border: 2px solid #FFFFFF;"
                           "   border-radius: 8px;"
                           "}"
                           "QPushButton:hover {"
                           "   background-color: %2;"
                           "}"
                           "QPushButton:pressed {"
                           "   padding-top: 3px;"
                           "}"
                           ).arg(colorBase, colorHover));
    return btn;
}