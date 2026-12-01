#ifndef HILOMUSICA_H
#define HILOMUSICA_H

#include <QObject>
#include <QUrl>

class QAudioOutput;
class QMediaPlayer;

class HiloMusica : public QObject
{
    Q_OBJECT

public:
    explicit HiloMusica(const QUrl &rutaPista, float volumenInicial = 0.5f, QObject *parent = nullptr);

public slots:
    void iniciar();
    void detener();
    void cambiarVolumen(float volumen);
    void pausar();
    void reanudar();

private:
    QUrl ruta;
    float volumen;
    QMediaPlayer *reproductor = nullptr;
    QAudioOutput *salidaAudio = nullptr;
};

#endif