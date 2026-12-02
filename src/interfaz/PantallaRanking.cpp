#include "PantallaRanking.h"
#include "Constantes.h"
#include "GestorPuntajes.h"
#include "Niveles.h"
#include "Tema.h"

#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

namespace {

QString formatearTiempo(int segundos)
{
    return QString("%1:%2").arg(segundos / 60, 2, 10, QChar('0')).arg(segundos % 60, 2, 10, QChar('0'));
}

}

PantallaRanking::PantallaRanking(QWidget *parent)
    : PantallaBase(parent)
{

    tablaPuntajes = new QTableWidget(0, 5, this);
    tablaPuntajes->setHorizontalHeaderLabels({"#", "Jugador", "Nivel", "Puntos", "Tiempo"});
    tablaPuntajes->verticalHeader()->hide();
    tablaPuntajes->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tablaPuntajes->setSelectionMode(QAbstractItemView::NoSelection);
    tablaPuntajes->setFocusPolicy(Qt::NoFocus);
    tablaPuntajes->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tablaPuntajes->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tablaPuntajes->setColumnWidth(0, Tema::px(40));
    tablaPuntajes->verticalHeader()->setDefaultSectionSize(Tema::px(28));
    tablaPuntajes->setFixedHeight(Tema::px(268));
    tablaPuntajes->setStyleSheet(QString(
        "QTableWidget { background-color: %1; color: white; %2 border: %5px solid %4; gridline-color: %3; }"
        "QHeaderView::section { background-color: %3; color: %4; %2 padding: %6px; border: none; }")
        .arg(Tema::PANEL.name(), Tema::fuenteCss(13, false), Tema::BORDE.name(), Tema::CONTORNO.name())
        .arg(Tema::px(3)).arg(Tema::px(4)));

    etiquetaTiempos = new QLabel(this);
    etiquetaTiempos->setTextFormat(Qt::RichText);
    etiquetaTiempos->setStyleSheet(QString("color: white; %1").arg(Tema::fuenteCss(13, false)));

    QPushButton *botonVolver = Tema::crearBoton(this, "VOLVER", Tema::MORADO, Tema::MORADO_CLARO, 200, 44, 17);

    auto *columna = new QVBoxLayout(this);
    columna->setContentsMargins(Tema::px(60), Tema::px(26), Tema::px(60), Tema::px(26));
    columna->setSpacing(Tema::px(10));
    columna->addWidget(Tema::crearTitulo(this, "RANKING", 34));
    columna->addWidget(Tema::crearEtiqueta(this, "Mejores puntajes", 15, Tema::ACENTO));
    columna->addWidget(tablaPuntajes);
    columna->addWidget(Tema::crearEtiqueta(this, "Mejores tiempos por nivel", 15, Tema::ACENTO));
    columna->addWidget(etiquetaTiempos);
    columna->addStretch();
    columna->addWidget(botonVolver, 0, Qt::AlignCenter);

    connect(botonVolver, &QPushButton::clicked, this, &PantallaRanking::volverPresionado);
}

void PantallaRanking::actualizar()
{
    const QList<RegistroPuntaje> mejores = GestorPuntajes::mejoresPuntajes(8);
    tablaPuntajes->setRowCount(mejores.size());
    for (int i = 0; i < mejores.size(); ++i) {
        const RegistroPuntaje &registro = mejores[i];
        const QString valores[] = {QString::number(i + 1), registro.usuario, QString::number(registro.nivel),
                                   QString::number(registro.puntos), formatearTiempo(registro.segundos)};
        for (int columna = 0; columna < 5; ++columna) {
            auto *celda = new QTableWidgetItem(valores[columna]);
            celda->setTextAlignment(Qt::AlignCenter);
            tablaPuntajes->setItem(i, columna, celda);
        }
    }

    QString html;
    for (int nivel = 1; nivel <= Niveles::TOTAL; ++nivel) {
        const QList<RegistroPuntaje> tiempos = GestorPuntajes::mejoresTiempos(nivel, 1);
        html += QString("Nivel %1: ").arg(nivel);
        html += tiempos.isEmpty() ? QString("sin completar<br>")
                                  : QString("%1 por <b>%2</b><br>").arg(formatearTiempo(tiempos.first().segundos),
                                                                         tiempos.first().usuario.toHtmlEscaped());
    }
    etiquetaTiempos->setText(html);
}
