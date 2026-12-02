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
    : QWidget(parent)
    , audio(gestorAudio)
{
    setFixedSize(Const::ANCHO, Const::ALTO);
    Tema::aplicarFondo(this);

    const QString estiloDeslizador = QString(
        "QSlider::groove:horizontal { height: 8px; background: %1; border-radius: 4px; }"
        "QSlider::sub-page:horizontal { background: %2; border-radius: 4px; }"
        "QSlider::handle:horizontal { background: white; width: 18px; margin: -6px 0; border-radius: 9px; }")
        .arg(Tema::BORDE.name(), Tema::ACENTO.name());

    deslizadorMusica = new QSlider(Qt::Horizontal, this);
    deslizadorMusica->setRange(0, 100);
    deslizadorMusica->setStyleSheet(estiloDeslizador);

    deslizadorEfectos = new QSlider(Qt::Horizontal, this);
    deslizadorEfectos->setRange(0, 100);
    deslizadorEfectos->setStyleSheet(estiloDeslizador);

    casillaSilencio = new QCheckBox("Silenciar todo el audio", this);
    casillaSilencio->setStyleSheet(QString("color: white; %1").arg(Tema::fuenteMono(15, false)));

    botonPausaMusica = Tema::crearBoton(this, "PAUSAR MÚSICA", Tema::AZUL, Tema::AZUL_CLARO, 220, 42, 15);

    listaCanciones = new QComboBox(this);
    listaCanciones->setFixedHeight(36);
    listaCanciones->setStyleSheet(QString(
        "QComboBox { background-color: %1; color: white; %2 border: 2px solid %3; border-radius: 6px; padding: 4px 10px; }"
        "QComboBox QAbstractItemView { background-color: %1; color: white; selection-background-color: %3; }")
        .arg(Tema::PANEL.name(), Tema::fuenteMono(14, false), Tema::BORDE.name()));
    QPushButton *botonBuscar = Tema::crearBoton(this, "BUSCAR ARCHIVO...", Tema::VERDE_AGUA, Tema::VERDE_AGUA_CLARO, 220, 42, 15);
    QPushButton *botonVolver = Tema::crearBoton(this, "VOLVER", Tema::GRIS, Tema::GRIS_CLARO, 200, 44, 17);

    auto *rejilla = new QGridLayout();
    rejilla->setHorizontalSpacing(18);
    rejilla->setVerticalSpacing(18);
    rejilla->addWidget(Tema::crearEtiqueta(this, "Volumen de la música", 15), 0, 0);
    rejilla->addWidget(deslizadorMusica, 0, 1);
    rejilla->addWidget(Tema::crearEtiqueta(this, "Volumen de efectos", 15), 1, 0);
    rejilla->addWidget(deslizadorEfectos, 1, 1);
    rejilla->addWidget(casillaSilencio, 2, 0, 1, 2);
    rejilla->addWidget(Tema::crearEtiqueta(this, "Canción", 15), 3, 0);
    rejilla->addWidget(listaCanciones, 3, 1);
    rejilla->setColumnStretch(1, 1);

    auto *columna = new QVBoxLayout(this);
    columna->setContentsMargins(70, 30, 70, 30);
    columna->setSpacing(16);
    columna->addWidget(Tema::crearTitulo(this, "AJUSTES", 34));
    columna->addSpacing(14);
    columna->addLayout(rejilla);
    columna->addSpacing(6);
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
