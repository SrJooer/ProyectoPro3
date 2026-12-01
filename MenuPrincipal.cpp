#include "MenuPrincipal.h"
#include "Constantes.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

MenuPrincipal::MenuPrincipal(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(Const::ANCHO, Const::ALTO);
    setStyleSheet("background-color: #0D0D1A;");

    auto *layoutPrincipal = new QVBoxLayout(this);
    layoutPrincipal->setContentsMargins(20, 20, 20, 20);

    auto *layoutCentro = new QVBoxLayout();
    layoutCentro->setAlignment(Qt::AlignCenter);
    layoutCentro->setSpacing(18);

    auto *titulo = new QLabel("BRICK BREAKER", this);
    titulo->setAlignment(Qt::AlignCenter);
    titulo->setStyleSheet(
        "color: #FFD2A8;"
        "font-family: 'Consolas';"
        "font-size: 44px;"
        "font-weight: bold;"
        "letter-spacing: 4px;"
        "margin-bottom: 28px;"
        );

    QPushButton *btnIniciarSesion = crearBoton("INICIAR SESIÓN", "#E63946", "#FF5A67");
    QPushButton *btnRegistrarse = crearBoton("REGISTRARSE", "#1D3557", "#2B4C7E");
    QPushButton *btnSalir = crearBoton("SALIR", "#2B2D42", "#4A4E69");

    layoutCentro->addWidget(titulo);
    layoutCentro->addWidget(btnIniciarSesion, 0, Qt::AlignCenter);
    layoutCentro->addWidget(btnRegistrarse, 0, Qt::AlignCenter);
    layoutCentro->addWidget(btnSalir, 0, Qt::AlignCenter);

    auto *barraInferior = new QHBoxLayout();
    barraInferior->addStretch();

    QPushButton *btnAjustes = crearBoton("AJUSTES", "#1E2235", "#323856", 130, 40);
    btnAjustes->setStyleSheet(
        "QPushButton {"
        "   background-color: #1E2235;"
        "   color: #FFFFFF;"
        "   font-family: 'Consolas';"
        "   font-size: 15px;"
        "   font-weight: bold;"
        "   border: 2px solid #FFFFFF;"
        "   border-radius: 6px;"
        "}"
        "QPushButton:hover {"
        "   background-color: #323856;"
        "}"
        "QPushButton:pressed {"
        "   padding-top: 2px;"
        "}"
        );
    barraInferior->addWidget(btnAjustes);

    layoutPrincipal->addStretch();
    layoutPrincipal->addLayout(layoutCentro);
    layoutPrincipal->addStretch();
    layoutPrincipal->addLayout(barraInferior);

    connect(btnIniciarSesion, &QPushButton::clicked, this, &MenuPrincipal::iniciarSesionPresionado);
    connect(btnRegistrarse, &QPushButton::clicked, this, &MenuPrincipal::registrarsePresionado);
    connect(btnAjustes, &QPushButton::clicked, this, &MenuPrincipal::ajustesPresionado);
    connect(btnSalir, &QPushButton::clicked, this, &MenuPrincipal::salirPresionado);
}

QPushButton *MenuPrincipal::crearBoton(const QString &texto, const QString &colorBase, const QString &colorHover, int ancho, int alto)
{
    auto *btn = new QPushButton(texto, this);
    btn->setFixedSize(ancho, alto);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setStyleSheet(QString(
                           "QPushButton {"
                           "   background-color: %1;"
                           "   color: #FFFFFF;"
                           "   font-family: 'Consolas';"
                           "   font-size: 19px;"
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