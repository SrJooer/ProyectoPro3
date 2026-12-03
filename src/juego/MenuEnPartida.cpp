#include "MenuEnPartida.h"
#include "Tema.h"

#include <QLabel>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QVBoxLayout>

MenuEnPartida::MenuEnPartida(QWidget *parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_TranslucentBackground);

    etiquetaDetalle = Tema::crearEtiqueta(this, "", 18);
    etiquetaDetalle->setAlignment(Qt::AlignCenter);

    botonContinuar = Tema::crearBoton(this, "CONTINUAR", Tema::ROSA, Tema::ROSA_CLARO, 260, 48);
    botonReiniciar = Tema::crearBoton(this, "REINICIAR NIVEL", Tema::AZUL, Tema::AZUL_CLARO, 260, 48);
    botonGuardar = Tema::crearBoton(this, "GUARDAR PARTIDA", Tema::VERDE_AGUA, Tema::VERDE_AGUA_CLARO, 260, 48);
    botonSiguiente = Tema::crearBoton(this, "SIGUIENTE NIVEL", Tema::ROSA, Tema::ROSA_CLARO, 260, 48);
    botonMenu = Tema::crearBoton(this, "MENÚ PRINCIPAL", Tema::MORADO, Tema::MORADO_CLARO, 260, 48);

    // Los botones no toman el foco: así las teclas (Espacio, Esc, R...) siguen yendo al juego.
    for (QPushButton *boton : {botonContinuar, botonReiniciar, botonGuardar, botonSiguiente, botonMenu})
        boton->setFocusPolicy(Qt::NoFocus);

    columna = new QVBoxLayout();
    columna->setAlignment(Qt::AlignCenter);
    columna->setSpacing(Tema::px(12));
    columna->addWidget(etiquetaDetalle, 0, Qt::AlignCenter);
    columna->addSpacing(Tema::px(8));
    for (QPushButton *boton : {botonSiguiente, botonContinuar, botonReiniciar, botonGuardar, botonMenu})
        columna->addWidget(boton, 0, Qt::AlignCenter);

    auto *principal = new QVBoxLayout(this);
    principal->setContentsMargins(Tema::px(20), Tema::px(20), Tema::px(20), Tema::px(20));
    principal->addStretch();
    principal->addLayout(columna);
    principal->addStretch();

    connect(botonContinuar, &QPushButton::clicked, this, &MenuEnPartida::continuarPresionado);
    connect(botonReiniciar, &QPushButton::clicked, this, &MenuEnPartida::reiniciarPresionado);
    connect(botonGuardar, &QPushButton::clicked, this, &MenuEnPartida::guardarPresionado);
    connect(botonSiguiente, &QPushButton::clicked, this, &MenuEnPartida::siguientePresionado);
    connect(botonMenu, &QPushButton::clicked, this, &MenuEnPartida::menuPresionado);
}

void MenuEnPartida::configurarModoLibre(bool activo)
{
    modoLibre = activo;
    botonReiniciar->setText(activo ? "NUEVA PARTIDA" : "REINICIAR NIVEL");
}

/** Muestra solo los botones que tienen sentido en cada situación. */
void MenuEnPartida::mostrar(Modo modo, const QString &titulo, const QString &detalle)
{
    delete tituloActual;
    tituloActual = Tema::crearTitulo(this, titulo, 38);
    columna->insertWidget(0, tituloActual, 0, Qt::AlignCenter);

    etiquetaDetalle->setText(detalle);
    etiquetaDetalle->setVisible(!detalle.isEmpty());

    botonContinuar->setVisible(modo == Modo::Pausa);
    botonGuardar->setVisible(modo == Modo::Pausa && !modoLibre);
    botonReiniciar->setVisible(modo == Modo::Pausa || modo == Modo::Derrota);
    botonSiguiente->setVisible(modo == Modo::NivelCompletado);
    botonMenu->setVisible(true);

    show();
    raise();
}

/** Un clic en el fondo del menú no debe llegar al juego (si no, avanzaría de nivel). */
void MenuEnPartida::mousePressEvent(QMouseEvent *evento)
{
    evento->accept();
}

void MenuEnPartida::paintEvent(QPaintEvent *)
{
    QPainter pintor(this);
    pintor.fillRect(rect(), Tema::VELO);   // velo semitransparente sobre el juego
}
