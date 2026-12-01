#include "MenuJuego.h"
#include "Constantes.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

MenuJuego::MenuJuego(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(Const::ANCHO, Const::ALTO);
    setStyleSheet("background-color: #0D0D1A;");

    auto *layoutPrincipal = new QVBoxLayout(this);
    layoutPrincipal->setContentsMargins(20, 20, 20, 20);

    auto *layoutCentro = new QVBoxLayout();
    layoutCentro->setAlignment(Qt::AlignCenter);
    layoutCentro->setSpacing(14);

    lblBienvenida = new QLabel("JUGADOR", this);
    lblBienvenida->setAlignment(Qt::AlignCenter);
    lblBienvenida->setStyleSheet(
        "color: #FFD2A8;"
        "font-family: 'Consolas';"
        "font-size: 34px;"
        "font-weight: bold;"
        "letter-spacing: 3px;"
        );

    lblRecord = new QLabel("RÉCORD: 0 PTS", this);
    lblRecord->setAlignment(Qt::AlignCenter);
    lblRecord->setStyleSheet(
        "color: #80ED99;"
        "font-family: 'Consolas';"
        "font-size: 17px;"
        "font-weight: bold;"
        "margin-bottom: 16px;"
        );

    QPushButton *btnJugar = crearBoton("JUGAR", "#E63946", "#FF5A67");
    QPushButton *btnRanking = crearBoton("RANKING", "#1D3557", "#2B4C7E");
    QPushButton *btnTutorial = crearBoton("TUTORIAL", "#2A9D8F", "#3BB5A6");
    QPushButton *btnCerrarSesion = crearBoton("CERRAR SESIÓN", "#2B2D42", "#4A4E69");

    layoutCentro->addWidget(lblBienvenida);
    layoutCentro->addWidget(lblRecord);
    layoutCentro->addWidget(btnJugar, 0, Qt::AlignCenter);
    layoutCentro->addWidget(btnRanking, 0, Qt::AlignCenter);
    layoutCentro->addWidget(btnTutorial, 0, Qt::AlignCenter);
    layoutCentro->addWidget(btnCerrarSesion, 0, Qt::AlignCenter);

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

    connect(btnJugar, &QPushButton::clicked, this, &MenuJuego::jugarPresionado);
    connect(btnRanking, &QPushButton::clicked, this, &MenuJuego::rankingPresionado);
    connect(btnTutorial, &QPushButton::clicked, this, &MenuJuego::tutorialPresionado);
    connect(btnCerrarSesion, &QPushButton::clicked, this, &MenuJuego::cerrarSesionPresionado);
    connect(btnAjustes, &QPushButton::clicked, this, &MenuJuego::ajustesPresionado);
}

void MenuJuego::establecerUsuario(const Usuario &usuario)
{
    lblBienvenida->setText(usuario.username.toUpper());
    lblRecord->setText(QString("RÉCORD: %1 PTS").arg(usuario.puntos));
}

QPushButton *MenuJuego::crearBoton(const QString &texto, const QString &colorBase, const QString &colorHover, int ancho, int alto)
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