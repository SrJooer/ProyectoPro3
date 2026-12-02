#include "MenuPrincipal.h"
#include "Constantes.h"
#include "Tema.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

MenuPrincipal::MenuPrincipal(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(Const::ANCHO, Const::ALTO);
    Tema::aplicarFondo(this);

    auto *columna = new QVBoxLayout();
    columna->setAlignment(Qt::AlignCenter);
    columna->setSpacing(18);

    QPushButton *botonIniciar = Tema::crearBoton(this, "INICIAR SESIÓN", Tema::ROJO, Tema::ROJO_CLARO, 260, 54);
    QPushButton *botonRegistrar = Tema::crearBoton(this, "REGISTRARSE", Tema::AZUL, Tema::AZUL_CLARO, 260, 54);
    QPushButton *botonSalir = Tema::crearBoton(this, "SALIR", Tema::GRIS, Tema::GRIS_CLARO, 260, 54);

    columna->addWidget(Tema::crearTitulo(this, "BRICK BREAKER", 44));
    columna->addSpacing(20);
    columna->addWidget(botonIniciar, 0, Qt::AlignCenter);
    columna->addWidget(botonRegistrar, 0, Qt::AlignCenter);
    columna->addWidget(botonSalir, 0, Qt::AlignCenter);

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

    connect(botonIniciar, &QPushButton::clicked, this, &MenuPrincipal::iniciarSesionPresionado);
    connect(botonRegistrar, &QPushButton::clicked, this, &MenuPrincipal::registrarsePresionado);
    connect(botonAjustes, &QPushButton::clicked, this, &MenuPrincipal::ajustesPresionado);
    connect(botonSalir, &QPushButton::clicked, this, &MenuPrincipal::salirPresionado);
}
