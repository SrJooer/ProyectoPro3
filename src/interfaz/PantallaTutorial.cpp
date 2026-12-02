#include "PantallaTutorial.h"
#include "Constantes.h"
#include "Tema.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace {

/** Cuadrito de color para la leyenda de bloques y power-ups. */
QString cuadro(const QColor &color)
{
    return QString("<span style='color:%1;'>&#9608;&#9608;</span>").arg(color.name());
}

}

PantallaTutorial::PantallaTutorial(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(Const::ANCHO, Const::ALTO);
    Tema::aplicarFondo(this);

    const QString texto = QString(
        "<p style='color:%1;'><b>CONTROLES</b></p>"
        "<p>Mover la paleta: flechas, A / D o el ratón.<br>"
        "Lanzar la pelota o disparar el láser: Espacio o clic.<br>"
        "Pausa: Esc.   Mostrar vectores de velocidad: V.<br>"
        "En pausa: R reinicia el nivel, G guarda la partida, M vuelve al menú.</p>"
        "<p style='color:%1;'><b>BLOQUES</b></p>"
        "<p>%2 Simple: 1 golpe.<br>"
        "%3%4%5 Reforzado: 2 o 3 golpes, cambia de color con el daño.<br>"
        "%6 Metálico: indestructible, solo rebota la pelota.</p>"
        "<p style='color:%1;'><b>POWER-UPS (caen de algunos bloques, atrápalos con la paleta)</b></p>"
        "<p>%7 A+ paleta larga &nbsp; %8 A- paleta corta &nbsp; %9 +O pelotas extra<br>"
        "%10 LS láser &nbsp; %11 x2 puntos dobles &nbsp; %12 +1 vida &nbsp; %13 &gt;&gt; pelota veloz</p>"
        "<p style='color:%1;'><b>RETO</b></p>"
        "<p>Cada nivel tiene un límite de tiempo. Si sobran segundos, ganas puntos extra.<br>"
        "Nivel 3: las filas se mueven y la pelota acelera con el tiempo.</p>")
        .arg(Tema::ACENTO.name(),
             cuadro(Tema::BLOQUE_SIMPLE),
             cuadro(Tema::BLOQUE_REFORZADO[2]), cuadro(Tema::BLOQUE_REFORZADO[1]), cuadro(Tema::BLOQUE_REFORZADO[0]),
             cuadro(Tema::BLOQUE_INDESTRUCTIBLE_BORDE),
             cuadro(Tema::EXITO), cuadro(Tema::ROJO_CLARO), cuadro(QColor("#8ECAE6")))
        .arg(cuadro(Tema::ACENTO), cuadro(QColor("#FFB703")), cuadro(Tema::VERDE_AGUA_CLARO), cuadro(QColor("#F4A261")));

    auto *contenido = new QLabel(texto, this);
    contenido->setTextFormat(Qt::RichText);
    contenido->setWordWrap(true);
    contenido->setStyleSheet(QString("color: white; %1").arg(Tema::fuenteMono(14, false)));

    QPushButton *botonVolver = Tema::crearBoton(this, "VOLVER", Tema::GRIS, Tema::GRIS_CLARO, 200, 44, 17);

    auto *columna = new QVBoxLayout(this);
    columna->setContentsMargins(60, 26, 60, 26);
    columna->addWidget(Tema::crearTitulo(this, "TUTORIAL", 34));
    columna->addWidget(contenido);
    columna->addStretch();
    columna->addWidget(botonVolver, 0, Qt::AlignCenter);

    connect(botonVolver, &QPushButton::clicked, this, &PantallaTutorial::volverPresionado);
}
