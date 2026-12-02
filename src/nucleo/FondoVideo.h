#ifndef FONDOVIDEO_H
#define FONDOVIDEO_H

#include <QImage>
#include <QObject>

class QMediaPlayer;
class QVideoSink;

/**
 * Video de fondo de los menús (Assets::VIDEO_MENU, en Recursos/Videos/). Hay UN solo
 * reproductor para toda la aplicación: así el video no se reinicia al cambiar de pantalla.
 *
 * Los fotogramas no se muestran en un widget de video (tapaba a los botones): se guardan
 * como imagen y cada PantallaBase los dibuja en su propio paintEvent.
 *
 * Solo reproduce mientras alguna pantalla lo está usando (solicitar / liberar), para no
 * gastar procesador cuando se juega. Si el archivo falta o no se puede reproducir,
 * funciona() es false y las pantallas usan su fondo de siempre (imagen o burbujas).
 */
class FondoVideo : public QObject
{
    Q_OBJECT

public:
    static FondoVideo &instancia();

    bool funciona() const { return hayArchivo && !fallo; }
    const QImage &fotograma() const { return actual; }

    /** Una pantalla empieza a mostrar el video (arranca la reproducción si estaba en pausa). */
    void solicitar();
    /** Una pantalla deja de mostrarlo; si nadie más lo usa, se pausa. */
    void liberar();

signals:
    void fotogramaNuevo();

private:
    explicit FondoVideo(QObject *padre);

    QMediaPlayer *reproductor = nullptr;
    QVideoSink *salida = nullptr;
    QImage actual;
    bool hayArchivo = false;
    bool fallo = false;
    int usuarios = 0;
};

#endif
