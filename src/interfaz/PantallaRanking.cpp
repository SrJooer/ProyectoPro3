#include "PantallaRanking.h"
#include "Constantes.h"
#include "GestorUsuarios.h"
#include "Niveles.h"
#include "Tema.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

#include <algorithm>

namespace {

QString formatearTiempo(int segundos)
{
    return QString("%1:%2").arg(segundos / 60, 2, 10, QChar('0')).arg(segundos % 60, 2, 10, QChar('0'));
}

/** Un número, o una raya si es 0 (el jugador todavía no tiene ese dato). */
QString numeroORaya(int valor)
{
    return valor > 0 ? QString::number(valor) : QString("—");
}

}

PantallaRanking::PantallaRanking(QWidget *parent)
    : PantallaBase(parent)
{
    tablaJugadores = new QTableWidget(0, 6, this);
    tablaJugadores->setHorizontalHeaderLabels({"#", "Jugador", "Historia", "Nivel", "Libre", "Oleada"});
    tablaJugadores->verticalHeader()->hide();
    tablaJugadores->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tablaJugadores->setSelectionMode(QAbstractItemView::NoSelection);
    tablaJugadores->setFocusPolicy(Qt::NoFocus);
    tablaJugadores->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tablaJugadores->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    tablaJugadores->setColumnWidth(0, Tema::px(40));
    tablaJugadores->verticalHeader()->setDefaultSectionSize(Tema::px(28));
    tablaJugadores->setFixedHeight(Tema::px(268));     // si hay muchos jugadores aparece la barra de desplazamiento
    tablaJugadores->setStyleSheet(QString(
        "QTableWidget { background-color: %1; color: white; %2 border: %5px solid %4; gridline-color: %3; }"
        "QHeaderView::section { background-color: %3; color: %4; %2 padding: %6px; border: none; }")
        .arg(Tema::PANEL.name(), Tema::fuenteCss(13, false), Tema::BORDE.name(), Tema::CONTORNO.name())
        .arg(Tema::px(3)).arg(Tema::px(4)));

    etiquetaOrden = Tema::crearEtiqueta(this, "", 15, Tema::ACENTO);
    botonOrden = Tema::crearBoton(this, "", Tema::AZUL, Tema::AZUL_CLARO, 230, 34, 13);

    auto *encabezado = new QHBoxLayout();
    encabezado->addWidget(etiquetaOrden);
    encabezado->addStretch();
    encabezado->addWidget(botonOrden);

    etiquetaTiempos = new QLabel(this);
    etiquetaTiempos->setTextFormat(Qt::RichText);
    etiquetaTiempos->setStyleSheet(QString("color: white; %1").arg(Tema::fuenteCss(13, false)));

    QPushButton *botonVolver = Tema::crearBoton(this, "VOLVER", Tema::MORADO, Tema::MORADO_CLARO, 200, 44, 17);

    auto *columna = new QVBoxLayout(this);
    columna->setContentsMargins(Tema::px(60), Tema::px(26), Tema::px(60), Tema::px(26));
    columna->setSpacing(Tema::px(10));
    columna->addWidget(Tema::crearTitulo(this, "RANKING", 34));
    columna->addLayout(encabezado);
    columna->addWidget(tablaJugadores);
    columna->addWidget(Tema::crearEtiqueta(this, "Mejores tiempos por nivel", 15, Tema::ACENTO));
    columna->addWidget(etiquetaTiempos);
    columna->addStretch();
    columna->addWidget(botonVolver, 0, Qt::AlignCenter);

    connect(botonOrden, &QPushButton::clicked, this, [this]() {
        ordenPorLibre = !ordenPorLibre;
        llenarTabla();
    });
    connect(botonVolver, &QPushButton::clicked, this, &PantallaRanking::volverPresionado);
}

void PantallaRanking::actualizar()
{
    // Todos los usuarios guardados, aunque nunca hayan jugado.
    const QList<Usuario> usuarios = GestorUsuarios::listarUsuarios();
    QStringList nombres;
    for (const Usuario &usuario : usuarios)
        nombres.append(usuario.username);

    jugadores = GestorPuntajes::resumenDe(nombres);
    // El récord guardado en la cuenta también vale para el modo historia (cuentas antiguas).
    for (int i = 0; i < jugadores.size(); ++i)
        jugadores[i].mejorHistoria = std::max(jugadores[i].mejorHistoria, usuarios[i].puntos);

    llenarTabla();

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

/** Ordena la lista según el modo elegido y la vuelca en la tabla. */
void PantallaRanking::llenarTabla()
{
    QList<ResumenJugador> ordenados = jugadores;
    if (ordenPorLibre) {
        std::stable_sort(ordenados.begin(), ordenados.end(), [](const ResumenJugador &a, const ResumenJugador &b) {
            if (a.mejorLibre != b.mejorLibre)
                return a.mejorLibre > b.mejorLibre;
            if (a.oleadaMaxima != b.oleadaMaxima)
                return a.oleadaMaxima > b.oleadaMaxima;
            return a.mejorHistoria > b.mejorHistoria;
        });
    } else {
        std::stable_sort(ordenados.begin(), ordenados.end(), [](const ResumenJugador &a, const ResumenJugador &b) {
            if (a.mejorHistoria != b.mejorHistoria)
                return a.mejorHistoria > b.mejorHistoria;
            if (a.nivelMaximo != b.nivelMaximo)
                return a.nivelMaximo > b.nivelMaximo;
            return a.mejorLibre > b.mejorLibre;
        });
    }

    etiquetaOrden->setText(ordenPorLibre ? "Jugadores · modo libre" : "Jugadores · modo historia");
    botonOrden->setText(ordenPorLibre ? "VER MODO HISTORIA" : "VER MODO LIBRE");

    tablaJugadores->setRowCount(ordenados.size());
    for (int i = 0; i < ordenados.size(); ++i) {
        const ResumenJugador &jugador = ordenados[i];
        const QString valores[] = {QString::number(i + 1), jugador.usuario, numeroORaya(jugador.mejorHistoria),
                                   numeroORaya(jugador.nivelMaximo), numeroORaya(jugador.mejorLibre),
                                   numeroORaya(jugador.oleadaMaxima)};
        for (int columna = 0; columna < 6; ++columna) {
            auto *celda = new QTableWidgetItem(valores[columna]);
            celda->setTextAlignment(Qt::AlignCenter);
            tablaJugadores->setItem(i, columna, celda);
        }
    }
}
