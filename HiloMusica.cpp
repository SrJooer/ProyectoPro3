#include "HiloMusica.h"

#include <QAudioOutput>
#include <QMediaPlayer>

HiloMusica::HiloMusica(const QUrl &rutaPista, float volumenInicial, QObject *parent)
    : QObject(parent)
    , ruta(rutaPista)
    , volumen(volumenInicial)
{
}

void HiloMusica::iniciar()
{
    salidaAudio = new QAudioOutput(this);
    salidaAudio->setVolume(volumen);

    reproductor = new QMediaPlayer(this);
    reproductor->setAudioOutput(salidaAudio);
    reproductor->setSource(ruta);
    reproductor->setLoops(QMediaPlayer::Infinite);
    reproductor->play();
}

void HiloMusica::detener()
{
    if (reproductor)
        reproductor->stop();
}

void HiloMusica::cambiarVolumen(float nuevoVolumen)
{
    volumen = nuevoVolumen;
    if (salidaAudio)
        salidaAudio->setVolume(volumen);
}

void HiloMusica::pausar()
{
    if (reproductor)
        reproductor->pause();
}

void HiloMusica::reanudar()
{
    if (reproductor)
        reproductor->play();
}