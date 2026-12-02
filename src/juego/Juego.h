#ifndef JUEGO_H
#define JUEGO_H

#include "GestorPartidas.h"

#include <QGraphicsView>

class GestorAudio;
class Hud;
class Partida;
class QGraphicsScene;

/**
 * La ventana del juego (QGraphicsView). Solo se encarga de la ENTRADA:
 * convierte teclas y ratón en órdenes para la Partida, y reenvía hacia
 * afuera lo que la Partida avisa (nivel completado, partida perdida...).
 *
 * Controles:  flechas / A-D / ratón mueven la paleta · Espacio o clic lanza
 * la pelota (o dispara el láser) · Esc pausa · V muestra los vectores.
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
    /** Libera la partida actual (al volver al menú). */
    void detener();

signals:
    void volverAlMenu();
    void guardarPartidaSolicitado(const PartidaGuardada &partida);
    void nivelCompletado(int nivel, int puntos, int segundosUsados);
    void juegoCompletado(int puntos, int segundosUsados);
    void partidaPerdida(int nivel, int puntos, int segundosUsados);

protected:
    void keyPressEvent(QKeyEvent *evento) override;
    void keyReleaseEvent(QKeyEvent *evento) override;
    void mouseMoveEvent(QMouseEvent *evento) override;
    void mousePressEvent(QMouseEvent *evento) override;

private:
    void dibujarEscenario();
    bool puedeSalirAlMenu() const;

    QGraphicsScene *escena = nullptr;
    Hud *hud = nullptr;
    Partida *partida = nullptr;
};

#endif
