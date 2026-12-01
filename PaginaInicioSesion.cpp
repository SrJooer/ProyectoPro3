#include "PaginaInicioSesion.h"
#include "Constantes.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

PaginaInicioSesion::PaginaInicioSesion(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(Const::ANCHO, Const::ALTO);
    setStyleSheet("background-color: #0D0D1A;");

    auto *layoutPrincipal = new QVBoxLayout(this);
    layoutPrincipal->setAlignment(Qt::AlignCenter);
    layoutPrincipal->setSpacing(14);

    auto *titulo = new QLabel("INICIAR SESIÓN", this);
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

    QPushButton *btnEntrar = crearBoton("ENTRAR", "#E63946", "#FF5A67", 300, 50);
    QPushButton *btnVolver = crearBoton("VOLVER", "#2B2D42", "#4A4E69", 300, 46);

    layoutPrincipal->addWidget(titulo);
    layoutPrincipal->addWidget(txtUsername, 0, Qt::AlignCenter);
    layoutPrincipal->addWidget(txtContrasena, 0, Qt::AlignCenter);
    layoutPrincipal->addWidget(lblEstado, 0, Qt::AlignCenter);
    layoutPrincipal->addSpacing(6);
    layoutPrincipal->addWidget(btnEntrar, 0, Qt::AlignCenter);
    layoutPrincipal->addWidget(btnVolver, 0, Qt::AlignCenter);

    connect(btnEntrar, &QPushButton::clicked, this, &PaginaInicioSesion::procesarInicioSesion);
    connect(txtContrasena, &QLineEdit::returnPressed, this, &PaginaInicioSesion::procesarInicioSesion);
    connect(btnVolver, &QPushButton::clicked, this, &PaginaInicioSesion::volverPresionado);
}

void PaginaInicioSesion::limpiarCampos()
{
    txtUsername->clear();
    txtContrasena->clear();
    lblEstado->clear();
}

void PaginaInicioSesion::procesarInicioSesion()
{
    const QString user = txtUsername->text().trimmed();
    const QString pass = txtContrasena->text().trimmed();

    if (user.isEmpty() || pass.isEmpty()) {
        lblEstado->setText("Completa ambos campos.");
        return;
    }

    Usuario encontrado;
    if (GestorUsuarios::validarLogin(user, pass, encontrado)) {
        limpiarCampos();
        emit inicioSesionExitoso(encontrado);
    } else {
        lblEstado->setText("Usuario o contraseña incorrectos.");
    }
}

QPushButton *PaginaInicioSesion::crearBoton(const QString &texto, const QString &colorBase, const QString &colorHover, int ancho, int alto)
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