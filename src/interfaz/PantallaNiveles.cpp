#include "PantallaNiveles.h"
#include "Constantes.h"
#include "GestorPuntajes.h"
#include "Tema.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

namespace {

QString formatearTiempo(int segundos)
{
    return QString("%1:%2").arg(segundos / 60, 2, 10, QChar('0')).arg(segundos % 60, 2, 10, QChar('0'));
}

}

PantallaNiveles::PantallaNiveles(QWidget *parent)
    : PantallaBase(parent)
{

    auto *columna = new QVBoxLayout(this);
    columna->setContentsMargins(Tema::px(60), Tema::px(30), Tema::px(60), Tema::px(30));
    columna->setSpacing(Tema::px(14));
    columna->addWidget(Tema::crearTitulo(this, "ELIGE UN NIVEL", 34));
    columna->addSpacing(Tema::px(10));

    const QColor colores[Niveles::TOTAL] = {Tema::VERDE_AGUA, Tema::AZUL, Tema::ROSA};
    const QColor coloresClaros[Niveles::TOTAL] = {Tema::VERDE_AGUA_CLARO, Tema::AZUL_CLARO, Tema::ROSA_CLARO};

    for (int i = 0; i < Niveles::TOTAL; ++i) {
        const Niveles::ConfiguracionNivel &nivel = Niveles::configuracion(i + 1);

        auto *panel = new QFrame(this);
        panel->setStyleSheet(QString("QFrame { background-color: %1; border: %3px solid %2; border-radius: %4px; }")
                                 .arg(Tema::PANEL.name(), Tema::CONTORNO.name())
                                 .arg(Tema::px(3)).arg(Tema::px(14)));
        auto *fila = new QHBoxLayout(panel);
        fila->setContentsMargins(Tema::px(14), Tema::px(10), Tema::px(14), Tema::px(10));

        QPushButton *boton = Tema::crearBoton(panel, QString("NIVEL %1").arg(i + 1), colores[i], coloresClaros[i], 150, 64, 20);

        auto *textos = new QVBoxLayout();
        auto *nombre = new QLabel(QString::fromUtf8(nivel.nombre), panel);
        nombre->setStyleSheet(QString("color: %1; %2 border: none; background: transparent;")
                                  .arg(Tema::ACENTO.name(), Tema::fuenteCss(17)));
        auto *descripcion = new QLabel(QString::fromUtf8(nivel.descripcion), panel);
        descripcion->setWordWrap(true);
        descripcion->setStyleSheet(QString("color: white; %1 border: none; background: transparent;")
                                       .arg(Tema::fuenteCss(13, false)));
        etiquetasRecord[i] = new QLabel(panel);
        etiquetasRecord[i]->setStyleSheet(QString("color: %1; %2 border: none; background: transparent;")
                                              .arg(Tema::EXITO.name(), Tema::fuenteCss(13, false)));
        textos->addWidget(nombre);
        textos->addWidget(descripcion);
        textos->addWidget(etiquetasRecord[i]);

        fila->addWidget(boton);
        fila->addSpacing(Tema::px(10));
        fila->addLayout(textos, 1);
        columna->addWidget(panel);

        connect(boton, &QPushButton::clicked, this, [this, i]() { emit nivelElegido(i + 1); });
    }

    columna->addStretch();
    QPushButton *botonVolver = Tema::crearBoton(this, "VOLVER", Tema::MORADO, Tema::MORADO_CLARO, 200, 44, 17);
    columna->addWidget(botonVolver, 0, Qt::AlignCenter);
    connect(botonVolver, &QPushButton::clicked, this, &PantallaNiveles::volverPresionado);
}

void PantallaNiveles::establecerUsuario(const QString &nombreUsuario)
{
    for (int i = 0; i < Niveles::TOTAL; ++i) {
        const int mejorPuntaje = GestorPuntajes::mejorPuntajeDe(nombreUsuario, i + 1);
        const int mejorTiempo = GestorPuntajes::mejorTiempoDe(nombreUsuario, i + 1);
        QString texto = "Sin jugar todavía";
        if (mejorPuntaje >= 0) {
            texto = QString("Mejor puntaje: %1").arg(mejorPuntaje);
            texto += (mejorTiempo >= 0) ? QString("   Mejor tiempo: %1").arg(formatearTiempo(mejorTiempo))
                                        : QString("   (aún sin completar)");
        }
        etiquetasRecord[i]->setText(texto);
    }
}
