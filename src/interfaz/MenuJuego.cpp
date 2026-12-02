#include "MenuJuego.h"
#include "Constantes.h"
#include "Tema.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

MenuJuego::MenuJuego(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(Const::ANCHO, Const::ALTO);
    Tema::aplicarFondo(this);

    etiquetaBienvenida = Tema::crearTitulo(this, "JUGADOR", 34);
    etiquetaRecord = new QLabel("RÉCORD: 0 PTS", this);
    etiquetaRecord->setAlignment(Qt::AlignCenter);
    etiquetaRecord->setStyleSheet(QString("color: %1; %2").arg(Tema::EXITO.name(), Tema::fuenteMono(17)));

    QPushButton *botonJugar = Tema::crearBoton(this, "JUGAR", Tema::ROJO, Tema::ROJO_CLARO, 260, 48);
    botonContinuar = Tema::crearBoton(this, "CONTINUAR PARTIDA", Tema::AZUL, Tema::AZUL_CLARO, 260, 48, 17);
    QPushButton *botonRanking = Tema::crearBoton(this, "RANKING", Tema::AZUL, Tema::AZUL_CLARO, 260, 48);
    QPushButton *botonTutorial = Tema::crearBoton(this, "TUTORIAL", Tema::VERDE_AGUA, Tema::VERDE_AGUA_CLARO, 260, 48);
    QPushButton *botonCerrarSesion = Tema::crearBoton(this, "CERRAR SESIÓN", Tema::GRIS, Tema::GRIS_CLARO, 260, 48);
    botonContinuar->hide();

    auto *columna = new QVBoxLayout();
    columna->setAlignment(Qt::AlignCenter);
    columna->setSpacing(12);
    columna->addWidget(etiquetaBienvenida);
    columna->addWidget(etiquetaRecord);
    columna->addSpacing(8);
    columna->addWidget(botonJugar, 0, Qt::AlignCenter);
    columna->addWidget(botonContinuar, 0, Qt::AlignCenter);
    columna->addWidget(botonRanking, 0, Qt::AlignCenter);
    columna->addWidget(botonTutorial, 0, Qt::AlignCenter);
    columna->addWidget(botonCerrarSesion, 0, Qt::AlignCenter);

    QPushButton *botonAjustes = Tema::crearBoton(this, "AJUSTES", QColor("#1E2235"), QColor("#323856"), 130, 40, 15);
    auto *barraInferior = new QHBoxLayout();
    barraInferior->addStretch();
    barraInferior->addWidget(botonAjustes);

    auto *principal = new QVBoxLayout(this);
    principal->setContentsMargins(20, 20, 20, 20);
    principal->addStretch();
    principal->addLayout(columna);
    principal->addStretch();
    principal->addLayout(barraInferior);

    connect(botonJugar, &QPushButton::clicked, this, &MenuJuego::jugarPresionado);
    connect(botonContinuar, &QPushButton::clicked, this, &MenuJuego::continuarPresionado);
    connect(botonRanking, &QPushButton::clicked, this, &MenuJuego::rankingPresionado);
    connect(botonTutorial, &QPushButton::clicked, this, &MenuJuego::tutorialPresionado);
    connect(botonCerrarSesion, &QPushButton::clicked, this, &MenuJuego::cerrarSesionPresionado);
    connect(botonAjustes, &QPushButton::clicked, this, &MenuJuego::ajustesPresionado);
}

void MenuJuego::establecerUsuario(const Usuario &usuario)
{
    etiquetaBienvenida->setText(usuario.username.toUpper());
    etiquetaRecord->setText(QString("RÉCORD: %1 PTS").arg(usuario.puntos));
}

void MenuJuego::mostrarBotonContinuar(bool visible)
{
    botonContinuar->setVisible(visible);
}
