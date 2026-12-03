#include "MenuJuego.h"
#include "Constantes.h"
#include "Tema.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

#include <algorithm>

MenuJuego::MenuJuego(QWidget *parent)
    : PantallaBase(parent)
{

    etiquetaBienvenida = Tema::crearTitulo(this, "JUGADOR", 34);
    etiquetaRecord = new QLabel("RÉCORD: 0 PTS", this);
    etiquetaRecord->setAlignment(Qt::AlignCenter);
    etiquetaRecord->setStyleSheet(QString("color: %1; %2").arg(Tema::EXITO.name(), Tema::fuenteCss(17)));

    QPushButton *botonHistoria = Tema::crearBoton(this, "MODO HISTORIA", Tema::ROSA, Tema::ROSA_CLARO, 260, 48);
    QPushButton *botonLibre = Tema::crearBoton(this, "MODO LIBRE", Tema::ROSA, Tema::ROSA_CLARO, 260, 48);
    botonContinuar = Tema::crearBoton(this, "CONTINUAR PARTIDA", Tema::AZUL, Tema::AZUL_CLARO, 260, 48, 17);
    QPushButton *botonRanking = Tema::crearBoton(this, "RANKING", Tema::AZUL, Tema::AZUL_CLARO, 260, 48);
    QPushButton *botonTutorial = Tema::crearBoton(this, "TUTORIAL", Tema::VERDE_AGUA, Tema::VERDE_AGUA_CLARO, 260, 48);
    QPushButton *botonCerrarSesion = Tema::crearBoton(this, "CERRAR SESIÓN", Tema::MORADO, Tema::MORADO_CLARO, 260, 48);
    botonContinuar->hide();

    auto *columna = new QVBoxLayout();
    columna->setAlignment(Qt::AlignCenter);
    columna->setSpacing(Tema::px(12));
    columna->addWidget(etiquetaBienvenida);
    columna->addWidget(etiquetaRecord);
    columna->addSpacing(Tema::px(8));
    columna->addWidget(botonHistoria, 0, Qt::AlignCenter);
    columna->addWidget(botonLibre, 0, Qt::AlignCenter);
    columna->addWidget(botonContinuar, 0, Qt::AlignCenter);
    columna->addWidget(botonRanking, 0, Qt::AlignCenter);
    columna->addWidget(botonTutorial, 0, Qt::AlignCenter);
    columna->addWidget(botonCerrarSesion, 0, Qt::AlignCenter);

    QPushButton *botonAjustes = Tema::crearBoton(this, "AJUSTES", Tema::AZUL, Tema::AZUL_CLARO, 130, 40, 15);
    auto *barraInferior = new QHBoxLayout();
    barraInferior->addStretch();
    barraInferior->addWidget(botonAjustes);

    auto *principal = new QVBoxLayout(this);
    principal->setContentsMargins(Tema::px(20), Tema::px(20), Tema::px(20), Tema::px(20));
    principal->addStretch();
    principal->addLayout(columna);
    principal->addStretch();
    principal->addLayout(barraInferior);

    connect(botonHistoria, &QPushButton::clicked, this, &MenuJuego::modoHistoriaPresionado);
    connect(botonLibre, &QPushButton::clicked, this, &MenuJuego::modoLibrePresionado);
    connect(botonContinuar, &QPushButton::clicked, this, &MenuJuego::continuarPresionado);
    connect(botonRanking, &QPushButton::clicked, this, &MenuJuego::rankingPresionado);
    connect(botonTutorial, &QPushButton::clicked, this, &MenuJuego::tutorialPresionado);
    connect(botonCerrarSesion, &QPushButton::clicked, this, &MenuJuego::cerrarSesionPresionado);
    connect(botonAjustes, &QPushButton::clicked, this, &MenuJuego::ajustesPresionado);
}

void MenuJuego::establecerUsuario(const Usuario &usuario, int recordLibre)
{
    etiquetaBienvenida->setText(usuario.username.toUpper());
    etiquetaRecord->setText(QString("RÉCORD HISTORIA: %1 PTS   ·   LIBRE: %2 PTS")
                                .arg(usuario.puntos).arg(std::max(0, recordLibre)));
}

void MenuJuego::mostrarBotonContinuar(bool visible)
{
    botonContinuar->setVisible(visible);
}
