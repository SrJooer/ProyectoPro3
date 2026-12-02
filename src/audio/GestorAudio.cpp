#include "GestorAudio.h"
#include "RutasApp.h"

#include <QAudioOutput>
#include <QDir>
#include <QFileInfo>
#include <QMediaPlayer>
#include <QSoundEffect>
#include <QUrl>
#include <QVariantAnimation>

#include <algorithm>

namespace {

struct DatosEfecto {
    const char *archivo;      // dentro de recursos.qrc
    double factorMusica;      // volumen al que baja la música mientras suena (1.0 = no la baja)
};

// Mismo orden que el enum GestorAudio::Efecto.
const DatosEfecto DATOS_EFECTOS[] = {
    {"rebote_pared",     0.92},
    {"rebote_paleta",    0.90},
    {"golpe_bloque",     0.90},
    {"bloque_destruido", 0.85},
    {"golpe_metal",      0.90},
    {"powerup_bueno",    0.70},
    {"powerup_malo",     0.70},
    {"laser",            0.85},
    {"vida_perdida",     0.60},
    {"vida_extra",       0.70},
    {"nivel_completado", 0.55},
    {"game_over",        0.55},
};

constexpr int DURACION_BAJADA_MS = 120;
constexpr int DURACION_RECUPERACION_MS = 450;

}

GestorAudio::GestorAudio(QObject *parent)
    : QObject(parent)
{
    salidaMusica = new QAudioOutput(this);
    reproductor = new QMediaPlayer(this);
    reproductor->setAudioOutput(salidaMusica);
    reproductor->setLoops(QMediaPlayer::Infinite);
    connect(reproductor, &QMediaPlayer::errorOccurred, this,
            [](QMediaPlayer::Error, const QString &texto) { qWarning("Audio: %s", qPrintable(texto)); });

    for (int i = 0; i < static_cast<int>(Efecto::Cantidad); ++i) {
        efectos[i] = new QSoundEffect(this);
        efectos[i]->setSource(QUrl(QString("qrc:/sonidos/%1.wav").arg(DATOS_EFECTOS[i].archivo)));
        connect(efectos[i], &QSoundEffect::playingChanged, this, &GestorAudio::alCambiarEstadoDeEfecto);
    }

    animacionDucking = new QVariantAnimation(this);
    connect(animacionDucking, &QVariantAnimation::valueChanged, this, [this](const QVariant &valor) {
        factorDucking = valor.toDouble();
        aplicarVolumenMusica();
    });

    // Canción por defecto: la primera de la carpeta Recursos/Musica (si existe).
    const QStringList canciones = cancionesDisponibles();
    if (!canciones.isEmpty())
        cambiarCancion(canciones.first());

    fijarVolumenMusica(volumenDeMusica);
    fijarVolumenEfectos(volumenDeEfectos);
}

GestorAudio::~GestorAudio()
{
    detenerMusica();
}

// =============================================================================
// Música
// =============================================================================

void GestorAudio::reproducirMusica()
{
    if (rutaCancion.isEmpty())
        return;
    reproductor->play();
    emit estadoMusicaCambiado(true);
}

void GestorAudio::pausarMusica()
{
    reproductor->pause();
    emit estadoMusicaCambiado(false);
}

void GestorAudio::reanudarMusica()
{
    reproducirMusica();
}

void GestorAudio::detenerMusica()
{
    reproductor->stop();
    emit estadoMusicaCambiado(false);
}

bool GestorAudio::musicaSonando() const
{
    return reproductor->playbackState() == QMediaPlayer::PlayingState;
}

bool GestorAudio::cambiarCancion(const QString &rutaArchivo)
{
    if (!QFileInfo::exists(rutaArchivo))
        return false;

    const bool estabaSonando = musicaSonando();
    rutaCancion = rutaArchivo;
    reproductor->setSource(QUrl::fromLocalFile(rutaArchivo));
    if (estabaSonando)
        reproductor->play();
    emit cancionCambiada(rutaCancion);
    return true;
}

QStringList GestorAudio::cancionesDisponibles() const
{
    const QDir carpeta(RutasApp::carpetaMusica());
    const QStringList filtros{"*.mp3", "*.wav", "*.ogg", "*.flac", "*.m4a"};
    QStringList rutas;
    for (const QString &nombre : carpeta.entryList(filtros, QDir::Files, QDir::Name))
        rutas << carpeta.filePath(nombre);
    return rutas;
}

// =============================================================================
// Volumen
// =============================================================================

void GestorAudio::fijarVolumenMusica(float volumen)
{
    volumenDeMusica = std::clamp(volumen, 0.0f, 1.0f);
    aplicarVolumenMusica();
}

void GestorAudio::fijarVolumenEfectos(float volumen)
{
    volumenDeEfectos = std::clamp(volumen, 0.0f, 1.0f);
    for (QSoundEffect *efecto : efectos)
        efecto->setVolume(volumenDeEfectos);
}

void GestorAudio::silenciar(bool silencio)
{
    silenciado = silencio;
    aplicarVolumenMusica();
    for (QSoundEffect *efecto : efectos)
        efecto->setMuted(silencio);
}

/** Volumen real de la música = volumen elegido x factor de ducking (0 si está silenciado). */
void GestorAudio::aplicarVolumenMusica()
{
    const float volumen = silenciado ? 0.0f : static_cast<float>(volumenDeMusica * factorDucking);
    salidaMusica->setVolume(volumen);
}

// =============================================================================
// Efectos y ducking
// =============================================================================

void GestorAudio::reproducirEfecto(Efecto efecto)
{
    const int indice = static_cast<int>(efecto);
    if (indice < 0 || indice >= static_cast<int>(Efecto::Cantidad) || silenciado)
        return;
    efectos[indice]->play();
    actualizarDucking();
}

void GestorAudio::alCambiarEstadoDeEfecto()
{
    actualizarDucking();
}

/** El factor más bajo entre los efectos que están sonando ahora (1.0 si no suena ninguno). */
double GestorAudio::factorObjetivoDucking() const
{
    double objetivo = 1.0;
    for (int i = 0; i < static_cast<int>(Efecto::Cantidad); ++i) {
        if (efectos[i]->isPlaying())
            objetivo = std::min(objetivo, DATOS_EFECTOS[i].factorMusica);
    }
    return objetivo;
}

/** Anima el volumen de la música hacia su nuevo objetivo: baja rápido y se recupera despacio. */
void GestorAudio::actualizarDucking()
{
    const double objetivo = musicaSonando() ? factorObjetivoDucking() : 1.0;
    if (qFuzzyCompare(objetivo, animacionDucking->endValue().toDouble()) && animacionDucking->state() == QAbstractAnimation::Running)
        return;

    animacionDucking->stop();
    animacionDucking->setStartValue(factorDucking);
    animacionDucking->setEndValue(objetivo);
    animacionDucking->setDuration(objetivo < factorDucking ? DURACION_BAJADA_MS : DURACION_RECUPERACION_MS);
    animacionDucking->start();
}
