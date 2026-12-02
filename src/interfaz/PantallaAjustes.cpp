#include "PantallaAjustes.h"
#include "Ajustes.h"
#include "Constantes.h"
#include "GestorAudio.h"
#include "Tema.h"

#include <QCheckBox>
#include <QComboBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QVBoxLayout>

PantallaAjustes::PantallaAjustes(GestorAudio *gestorAudio, QWidget *parent)
    : PantallaBase(parent)
    , audio(gestorAudio)
{

    const QString estiloDeslizador = QString(
        "QSlider { min-height: %4px; }"
        "QSlider::groove:horizontal { height: %5px; background: %1; border-radius: %6px; }"
        "QSlider::sub-page:horizontal { background: %2; border-radius: %6px; }"
        "QSlider::handle:horizontal { background: white; border: %7px solid %3; width: %8px;"
        " margin: -%9px 0; border-radius: %10px; }")
        .arg(Tema::BORDE.name(), Tema::ACENTO.name(), Tema::CONTORNO.name())
        .arg(Tema::px(24)).arg(Tema::px(8)).arg(Tema::px(4)).arg(Tema::px(2))
        .arg(Tema::px(18)).arg(Tema::px(7)).arg(Tema::px(11));

    deslizadorMusica = new QSlider(Qt::Horizontal, this);
    deslizadorMusica->setRange(0, 100);
    deslizadorMusica->setStyleSheet(estiloDeslizador);

    deslizadorEfectos = new QSlider(Qt::Horizontal, this);
    deslizadorEfectos->setRange(0, 100);
    deslizadorEfectos->setStyleSheet(estiloDeslizador);

    casillaSilencio = new QCheckBox("Silenciar todo el audio", this);
    const QString estiloCasilla = QString("QCheckBox { color: white; %1 spacing: %2px; }"
                                          "QCheckBox::indicator { width: %3px; height: %3px; }")
                                      .arg(Tema::fuenteCss(15, false)).arg(Tema::px(10)).arg(Tema::px(20));
    casillaSilencio->setStyleSheet(estiloCasilla);

    casillaPantallaCompleta = new QCheckBox("Pantalla completa (también con F11)", this);
    casillaPantallaCompleta->setStyleSheet(estiloCasilla);

    botonPausaMusica = Tema::crearBoton(this, "PAUSAR MÚSICA", Tema::AZUL, Tema::AZUL_CLARO, 220, 42, 15);

    listaCanciones = new QComboBox(this);
    listaCanciones->setFixedHeight(Tema::px(36));
    listaCanciones->setStyleSheet(QString(
        "QComboBox { background-color: %1; color: white; %2 border: %4px solid %3; border-radius: %5px; padding: %6px %7px; }"
        "QComboBox QAbstractItemView { background-color: %1; color: white; selection-background-color: %3; }")
        .arg(Tema::PANEL.name(), Tema::fuenteCss(14, false), Tema::BORDE.name())
        .arg(Tema::px(2)).arg(Tema::px(8)).arg(Tema::px(4)).arg(Tema::px(10)));
    QPushButton *botonBuscar = Tema::crearBoton(this, "BUSCAR ARCHIVO...", Tema::VERDE_AGUA, Tema::VERDE_AGUA_CLARO, 220, 42, 15);
    QPushButton *botonVolver = Tema::crearBoton(this, "VOLVER", Tema::MORADO, Tema::MORADO_CLARO, 200, 44, 17);

    auto *rejilla = new QGridLayout();
    rejilla->setHorizontalSpacing(Tema::px(18));
    rejilla->setVerticalSpacing(Tema::px(18));
    rejilla->addWidget(Tema::crearEtiqueta(this, "Volumen de la música", 15), 0, 0);
    rejilla->addWidget(deslizadorMusica, 0, 1);
    rejilla->addWidget(Tema::crearEtiqueta(this, "Volumen de efectos", 15), 1, 0);
    rejilla->addWidget(deslizadorEfectos, 1, 1);
    rejilla->addWidget(casillaSilencio, 2, 0, 1, 2);
    rejilla->addWidget(casillaPantallaCompleta, 4, 0, 1, 2);
    rejilla->addWidget(Tema::crearEtiqueta(this, "Canción", 15), 3, 0);
    rejilla->addWidget(listaCanciones, 3, 1);
    rejilla->setColumnStretch(1, 1);

    auto *columna = new QVBoxLayout(this);
    columna->setContentsMargins(Tema::px(70), Tema::px(30), Tema::px(70), Tema::px(30));
    columna->setSpacing(Tema::px(16));
    columna->addWidget(Tema::crearTitulo(this, "AJUSTES", 34));
    columna->addSpacing(Tema::px(14));
    columna->addLayout(rejilla);
    columna->addSpacing(Tema::px(6));
    columna->addWidget(botonPausaMusica, 0, Qt::AlignCenter);
    columna->addWidget(botonBuscar, 0, Qt::AlignCenter);
    columna->addStretch();
    columna->addWidget(botonVolver, 0, Qt::AlignCenter);

    connect(deslizadorMusica, &QSlider::valueChanged, this, &PantallaAjustes::alCambiarVolumenMusica);
    connect(deslizadorEfectos, &QSlider::valueChanged, this, &PantallaAjustes::alCambiarVolumenEfectos);
    connect(casillaSilencio, &QCheckBox::toggled, this, &PantallaAjustes::alCambiarSilencio);
    connect(botonPausaMusica, &QPushButton::clicked, this, &PantallaAjustes::alPulsarPausaMusica);
    connect(listaCanciones, &QComboBox::activated, this, &PantallaAjustes::alElegirCancionDeLaLista);
    connect(botonBuscar, &QPushButton::clicked, this, &PantallaAjustes::alBuscarArchivoDeMusica);
    connect(botonVolver, &QPushButton::clicked, this, &PantallaAjustes::volverPresionado);
    connect(casillaPantallaCompleta, &QCheckBox::toggled, this, [this](bool activa) {
        if (!actualizandoControles)
            emit pantallaCompletaCambiada(activa);
    });
    connect(audio, &GestorAudio::estadoMusicaCambiado, this, [this]() { actualizarTextoBotonMusica(); });

    actualizar();
}

/** Pone los controles con los valores actuales sin disparar los slots (por eso la bandera). */
void PantallaAjustes::actualizar()
{
    actualizandoControles = true;
    deslizadorMusica->setValue(static_cast<int>(audio->volumenMusica() * 100));
    deslizadorEfectos->setValue(static_cast<int>(audio->volumenEfectos() * 100));
    casillaSilencio->setChecked(audio->estaSilenciado());
    llenarListaDeCanciones();
    actualizarTextoBotonMusica();
    actualizandoControles = false;
}

/** Refleja el modo de ventana actual (por si se cambió con F11) sin volver a emitir la señal. */
void PantallaAjustes::mostrarPantallaCompleta(bool activa)
{
    const bool anterior = actualizandoControles;
    actualizandoControles = true;
    casillaPantallaCompleta->setChecked(activa);
    actualizandoControles = anterior;
}

void PantallaAjustes::llenarListaDeCanciones()
{
    listaCanciones->clear();
    int indiceActual = -1;
    const QStringList canciones = audio->cancionesDisponibles();
    for (const QString &ruta : canciones) {
        listaCanciones->addItem(QFileInfo(ruta).completeBaseName(), ruta);
        if (ruta == audio->cancionActual())
            indiceActual = listaCanciones->count() - 1;
    }
    // Si la canción actual viene de otra carpeta (elegida con "Buscar archivo"), también se muestra.
    if (indiceActual < 0 && !audio->cancionActual().isEmpty()) {
        listaCanciones->addItem(QFileInfo(audio->cancionActual()).completeBaseName(), audio->cancionActual());
        indiceActual = listaCanciones->count() - 1;
    }
    listaCanciones->setCurrentIndex(indiceActual);
}

void PantallaAjustes::actualizarTextoBotonMusica()
{
    botonPausaMusica->setText(audio->musicaSonando() ? "PAUSAR MÚSICA" : "REANUDAR MÚSICA");
}

void PantallaAjustes::guardarPreferencias()
{
    PreferenciasAudio preferencias;
    preferencias.volumenMusica = static_cast<int>(audio->volumenMusica() * 100);
    preferencias.volumenEfectos = static_cast<int>(audio->volumenEfectos() * 100);
    preferencias.silencio = audio->estaSilenciado();
    preferencias.cancion = audio->cancionActual();
    Ajustes::guardarAudio(preferencias);
}

void PantallaAjustes::alCambiarVolumenMusica(int valor)
{
    audio->fijarVolumenMusica(valor / 100.0f);
    if (!actualizandoControles)
        guardarPreferencias();
}

void PantallaAjustes::alCambiarVolumenEfectos(int valor)
{
    audio->fijarVolumenEfectos(valor / 100.0f);
    if (actualizandoControles)
        return;
    audio->reproducirEfecto(GestorAudio::Efecto::RebotePaleta);   // pequeña muestra del volumen
    guardarPreferencias();
}

void PantallaAjustes::alCambiarSilencio(bool silencio)
{
    audio->silenciar(silencio);
    if (!actualizandoControles)
        guardarPreferencias();
}

void PantallaAjustes::alPulsarPausaMusica()
{
    if (audio->musicaSonando())
        audio->pausarMusica();
    else
        audio->reanudarMusica();
}

void PantallaAjustes::alElegirCancionDeLaLista(int indice)
{
    if (indice < 0)
        return;
    if (audio->cambiarCancion(listaCanciones->itemData(indice).toString()))
        guardarPreferencias();
}

void PantallaAjustes::alBuscarArchivoDeMusica()
{
    const QString ruta = QFileDialog::getOpenFileName(this, "Elegir canción", QString(),
                                                      "Audio (*.mp3 *.wav *.ogg *.flac *.m4a)");
    if (ruta.isEmpty())
        return;
    if (audio->cambiarCancion(ruta)) {
        audio->reproducirMusica();
        guardarPreferencias();
        actualizar();
    }
}
