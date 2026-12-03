#ifndef JUEGO_H
#define JUEGO_H

#include "FondoDecorativo.h"
#include "GestorPartidas.h"

#include <QElapsedTimer>
#include <QGraphicsView>
#include <QPixmap>

class GestorAudio;
class Hud;
class MenuEnPartida;
class Partida;
class QGraphicsScene;
class QTimer;

/**
 * La ventana del juego (QGraphicsView). Se encarga de la ENTRADA (convierte teclas y
 * ratón en órdenes para la Partida) y del FONDO (imagen de Assets.h, o burbujas animadas).
 * Reenvía hacia afuera lo que la Partida avisa (nivel completado, partida perdida...).
 *
 * Controles:  flechas / A-D / ratón mueven la paleta · Espacio o clic lanza la
 * pelota (o dispara el láser) · Esc pausa.
 *
 * Pantalla completa: la escena SIEMPRE mide 800x600 (la lógica no cambia); la vista se
 * escala para llenar la ventana sin deformarse y el espacio sobrante se rellena con el fondo.
 * En pausa o al terminar:  R reinicia el nivel · G guarda · M vuelve al menú.
 */
class Juego : public QGraphicsView
{
    Q_OBJECT

public:
    explicit Juego(GestorAudio *audio, QWidget *parent = nullptr);
    ~Juego() override;

    void iniciarNivel(int numeroNivel);
    void continuarPartida(const PartidaGuardada &guardada);
    void iniciarModoLibre();
    /** Libera la partida actual (al volver al menú). */
    void detener();

signals:
    void volverAlMenu();
    void guardarPartidaSolicitado(const PartidaGuardada &partida);
    void nivelCompletado(int nivel, int puntos, int segundosUsados);
    void juegoCompletado(int puntos, int segundosUsados);
    void partidaPerdida(int nivel, int puntos, int segundosUsados);
    void modoLibreTerminado(int puntos, int segundosJugados, int oleada);

protected:
    void keyPressEvent(QKeyEvent *evento) override;
    void keyReleaseEvent(QKeyEvent *evento) override;
    void mouseMoveEvent(QMouseEvent *evento) override;
    void mousePressEvent(QMouseEvent *evento) override;
    void drawBackground(QPainter *pintor, const QRectF &zona) override;
    void showEvent(QShowEvent *evento) override;
    void hideEvent(QHideEvent *evento) override;
    void resizeEvent(QResizeEvent *evento) override;

private:
    void dibujarParedes();
    void ajustarAVentana();
    bool puedeSalirAlMenu() const;
    const char *fondoDelNivel() const;
    const QPixmap &fondoParaVentana(const char *ruta);

    QGraphicsScene *escena = nullptr;
    Hud *hud = nullptr;
    Partida *partida = nullptr;
    MenuEnPartida *menuPartida = nullptr;   // botones de pausa / nivel completado / fin

    FondoDecorativo burbujas;
    QTimer *animacionFondo = nullptr;
    QElapsedTimer cronometroFondo;
    QPixmap fondoEnCache;                   // imagen de fondo ya escalada al tamaño de la ventana
    QString rutaEnCache;
    QSize tamanoEnCache;
    QRectF areaVisible;                     // parte de la escena que se ve (incluye las barras laterales)
};

#endif
