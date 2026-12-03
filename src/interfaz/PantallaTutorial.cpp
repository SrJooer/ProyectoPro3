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
    : PantallaBase(parent)
{

    const QString texto = QString(
        "<p style='color:%1;'><b>CONTROLES</b></p>"
        "<p>Mover la paleta: flechas, A / D o el ratón.<br>"
        "Lanzar la pelota o disparar el láser: Espacio o clic.<br>"
        "Pausa: Esc. &nbsp; Pantalla completa: F11.<br>"
        "En pausa: R reinicia, G guarda la partida (solo modo historia), M vuelve al menú.</p>"
        "<p style='color:%1;'><b>BLOQUES</b></p>"
        "<p>%2 Simple: 1 golpe.<br>"
        "%3%4%5 Reforzado: 2 o 3 golpes, cambia de color con el daño.<br>"
        "%6 Metálico: indestructible, solo rebota la pelota.</p>"
        "<p style='color:%1;'><b>POWER-UPS (caen de algunos bloques, atrápalos con la paleta)</b></p>"
        "<p>%7 A+ paleta larga &nbsp; %8 A- paleta corta &nbsp; %9 +O pelotas extra<br>"
        "%10 LS láser &nbsp; %11 x2 puntos dobles &nbsp; %12 +1 vida &nbsp; %13 &gt;&gt; pelota veloz<br>"
        "Solo modo libre: %14 BOM bomba &nbsp; %15 ESC escudo &nbsp; %16 HIE congela la bajada &nbsp; %17 FUE pelota de fuego</p>"
        "<p style='color:%1;'><b>MODO HISTORIA</b></p>"
        "<p>3 niveles con límite de tiempo; los segundos que sobran dan puntos extra.<br>"
        "Nivel 3: las filas se mueven y la pelota acelera con el tiempo.</p>"
        "<p style='color:%1;'><b>MODO LIBRE</b></p>"
        "<p>Sin tiempo: cada pocos segundos baja la matriz y entra una fila nueva. Pierdes si un bloque cruza la "
        "línea rosa o si se te acaban las vidas.<br>"
        "Cada 5 filas sube la oleada (bloques más duros, pelota más rápida). Rompe bloques sin tocar la paleta "
        "para el COMBO, y llena el medidor para el MODO CAOS: llueven power-ups.</p>")
        .arg(Tema::ACENTO.name(),
             cuadro(Tema::BLOQUE_SIMPLE_FILAS[0]),
             cuadro(Tema::BLOQUE_REFORZADO[2]), cuadro(Tema::BLOQUE_REFORZADO[1]), cuadro(Tema::BLOQUE_REFORZADO[0]),
             cuadro(Tema::BLOQUE_INDESTRUCTIBLE_BORDE),
             cuadro(Tema::EXITO), cuadro(Tema::ROSA_CLARO), cuadro(Tema::POWERUP_PELOTAS))
        .arg(cuadro(Tema::ACENTO), cuadro(Tema::POWERUP_PUNTOS), cuadro(Tema::VERDE_AGUA_CLARO), cuadro(Tema::POWERUP_VELOCIDAD),
             cuadro(Tema::POWERUP_BOMBA), cuadro(Tema::POWERUP_ESCUDO), cuadro(Tema::POWERUP_HIELO),
             cuadro(Tema::POWERUP_FUEGO));

    auto *contenido = new QLabel(texto, this);
    contenido->setTextFormat(Qt::RichText);
    contenido->setWordWrap(true);
    contenido->setStyleSheet(QString("color: white; %1").arg(Tema::fuenteCss(12, false)));

    QPushButton *botonVolver = Tema::crearBoton(this, "VOLVER", Tema::MORADO, Tema::MORADO_CLARO, 200, 44, 17);

    auto *columna = new QVBoxLayout(this);
    columna->setContentsMargins(Tema::px(60), Tema::px(26), Tema::px(60), Tema::px(26));
    columna->addWidget(Tema::crearTitulo(this, "TUTORIAL", 34));
    columna->addWidget(contenido);
    columna->addStretch();
    columna->addWidget(botonVolver, 0, Qt::AlignCenter);

    connect(botonVolver, &QPushButton::clicked, this, &PantallaTutorial::volverPresionado);
}
