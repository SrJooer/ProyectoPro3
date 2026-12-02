#ifndef PANTALLAAJUSTES_H
#define PANTALLAAJUSTES_H

#include "PantallaBase.h"

class GestorAudio;
class QCheckBox;
class QComboBox;
class QPushButton;
class QSlider;

/** Ajustes de pantalla completa y de audio: volumen de música y efectos, silencio, pausar música y elegir canción. */
class PantallaAjustes : public PantallaBase
{
    Q_OBJECT

public:
    explicit PantallaAjustes(GestorAudio *audio, QWidget *parent = nullptr);
    /** Sincroniza los controles con el estado actual del audio. */
    void actualizar();
    /** Marca o desmarca la casilla de pantalla completa sin emitir la señal. */
    void mostrarPantallaCompleta(bool activa);

signals:
    void volverPresionado();
    void pantallaCompletaCambiada(bool activa);

private slots:
    void alCambiarVolumenMusica(int valor);
    void alCambiarVolumenEfectos(int valor);
    void alCambiarSilencio(bool silencio);
    void alPulsarPausaMusica();
    void alElegirCancionDeLaLista(int indice);
    void alBuscarArchivoDeMusica();

private:
    void guardarPreferencias();
    void llenarListaDeCanciones();
    void actualizarTextoBotonMusica();

    GestorAudio *audio;
    QSlider *deslizadorMusica = nullptr;
    QSlider *deslizadorEfectos = nullptr;
    QCheckBox *casillaSilencio = nullptr;
    QCheckBox *casillaPantallaCompleta = nullptr;
    QPushButton *botonPausaMusica = nullptr;
    QComboBox *listaCanciones = nullptr;
    bool actualizandoControles = false;
};

#endif
