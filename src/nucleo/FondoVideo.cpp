#include "FondoVideo.h"
#include "Assets.h"
#include "RutasApp.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QMediaPlayer>
#include <QTimer>
#include <QUrl>
#include <QVideoFrame>
#include <QVideoSink>

FondoVideo &FondoVideo::instancia()
{
    // Su padre es la aplicación: Qt lo borra al cerrar, antes de apagar el sistema de medios.
    static FondoVideo *unica = new FondoVideo(QCoreApplication::instance());
    return *unica;
}

FondoVideo::FondoVideo(QObject *padre)
    : QObject(padre)
{
    const QString ruta = QDir(RutasApp::carpetaVideos()).filePath(QString::fromUtf8(Assets::VIDEO_MENU));
    hayArchivo = QFileInfo(ruta).isFile();
    if (!hayArchivo)
        return;

    reproductor = new QMediaPlayer(this);       // sin salida de audio: el video va mudo
    salida = new QVideoSink(this);
    reproductor->setVideoSink(salida);

#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    reproductor->setLoops(QMediaPlayer::Infinite);
#else
    connect(reproductor, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus estado) {
        if (estado == QMediaPlayer::EndOfMedia) {
            reproductor->setPosition(0);
            reproductor->play();
        }
    });
#endif

    connect(salida, &QVideoSink::videoFrameChanged, this, [this](const QVideoFrame &fotogramaVideo) {
        if (!fotogramaVideo.isValid())
            return;
        actual = fotogramaVideo.toImage();
        emit fotogramaNuevo();
    });
    connect(reproductor, &QMediaPlayer::errorOccurred, this, [this](QMediaPlayer::Error, const QString &) {
        fallo = true;                            // las pantallas vuelven a su fondo normal
        actual = QImage();
        emit fotogramaNuevo();
    });

    reproductor->setSource(QUrl::fromLocalFile(ruta));
}

void FondoVideo::solicitar()
{
    ++usuarios;
    if (reproductor && !fallo)
        reproductor->play();
}

void FondoVideo::liberar()
{
    --usuarios;
    // Al cambiar de pantalla una se oculta y otra se muestra casi a la vez: se espera un
    // instante para pausar solo si de verdad nadie lo está usando (por ejemplo, al jugar).
    QTimer::singleShot(0, this, [this]() {
        if (usuarios <= 0 && reproductor)
            reproductor->pause();
    });
}
