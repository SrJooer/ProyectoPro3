#ifndef GESTORAUDIO_H
#define GESTORAUDIO_H

#include <QObject>
#include <QString>
#include <QStringList>

class QAudioOutput;
class QMediaPlayer;
class QSoundEffect;
class QVariantAnimation;

/**
 * Todo el audio del juego en una sola clase: música de fondo y efectos de sonido.
 *
 * Música : reproducir, pausar, reanudar, detener, cambiar de canción y volumen.
 * Efectos: sonidos cortos (rebotes, power-ups...). Mientras suenan, la música baja
 *          su volumen un poco ("ducking") para darles espacio y luego se recupera
 *          suavemente. Los efectos importantes bajan más la música que los frecuentes.
 *
 * Nadie más usa QMediaPlayer ni QSoundEffect: el resto del programa solo llama a
 * esta clase, así el audio se puede cambiar sin tocar el juego.
 */
class GestorAudio : public QObject
{
    Q_OBJECT

public:
    enum class Efecto {
        ReboteParedes,
        RebotePaleta,
        GolpeBloque,
        BloqueDestruido,
        GolpeMetal,
        PowerUpBueno,
        PowerUpMalo,
        Laser,
        VidaPerdida,
        VidaExtra,
        NivelCompletado,
        GameOver,
        Cantidad
    };

    explicit GestorAudio(QObject *parent = nullptr);
    ~GestorAudio() override;

    // ---- Música --------------------------------------------------------------
    void reproducirMusica();
    void pausarMusica();
    void reanudarMusica();
    void detenerMusica();
    bool musicaSonando() const;

    /** Cambia la canción de fondo (si estaba sonando, la nueva empieza a sonar). */
    bool cambiarCancion(const QString &rutaArchivo);
    QString cancionActual() const { return rutaCancion; }
    /** Archivos de audio de la carpeta Recursos/Musica. */
    QStringList cancionesDisponibles() const;

    // ---- Volumen (0.0 a 1.0) -------------------------------------------------
    void fijarVolumenMusica(float volumen);
    float volumenMusica() const { return volumenDeMusica; }
    void fijarVolumenEfectos(float volumen);
    float volumenEfectos() const { return volumenDeEfectos; }
    void silenciar(bool silencio);
    bool estaSilenciado() const { return silenciado; }

    // ---- Efectos -------------------------------------------------------------
    void reproducirEfecto(Efecto efecto);

signals:
    void cancionCambiada(const QString &rutaArchivo);
    void estadoMusicaCambiado(bool sonando);

private slots:
    void alCambiarEstadoDeEfecto();

private:
    void aplicarVolumenMusica();
    void actualizarDucking();
    double factorObjetivoDucking() const;

    QMediaPlayer *reproductor = nullptr;
    QAudioOutput *salidaMusica = nullptr;
    QSoundEffect *efectos[static_cast<int>(Efecto::Cantidad)] = {};
    QVariantAnimation *animacionDucking = nullptr;

    QString rutaCancion;
    float volumenDeMusica = 0.4f;
    float volumenDeEfectos = 0.7f;
    bool silenciado = false;
    double factorDucking = 1.0;     // 1.0 = música a su volumen normal
};

#endif
