#include "MenuPrincipal.h"
#include "Constantes.h"
#include "Tema.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

MenuPrincipal::MenuPrincipal(QWidget *parent)
    : PantallaBase(parent)
{

    auto *columna = new QVBoxLayout();
    columna->setAlignment(Qt::AlignCenter);
    columna->setSpacing(Tema::px(18));

    QPushButton *botonIniciar = Tema::crearBoton(this, "INICIAR SESIÓN", Tema::ROSA, Tema::ROSA_CLARO, 260, 54);
    QPushButton *botonRegistrar = Tema::crearBoton(this, "REGISTRARSE", Tema::AZUL, Tema::AZUL_CLARO, 260, 54);
    QPushButton *botonSalir = Tema::crearBoton(this, "SALIR", Tema::MORADO, Tema::MORADO_CLARO, 260, 54);

    columna->addWidget(Tema::crearLogo(this, "BRICK BREAKER", 56));
    columna->addSpacing(Tema::px(20));
    columna->addWidget(botonIniciar, 0, Qt::AlignCenter);
    columna->addWidget(botonRegistrar, 0, Qt::AlignCenter);
    columna->addWidget(botonSalir, 0, Qt::AlignCenter);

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

    connect(botonIniciar, &QPushButton::clicked, this, &MenuPrincipal::iniciarSesionPresionado);
    connect(botonRegistrar, &QPushButton::clicked, this, &MenuPrincipal::registrarsePresionado);
    connect(botonAjustes, &QPushButton::clicked, this, &MenuPrincipal::ajustesPresionado);
    connect(botonSalir, &QPushButton::clicked, this, &MenuPrincipal::salirPresionado);
}
