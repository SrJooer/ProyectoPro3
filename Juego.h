#ifndef JUEGO_H
#define JUEGO_H

#include <QElapsedTimer>
#include <QGraphicsView>
#include <QString>

class QGraphicsScene;
class QGraphicsSimpleTextItem;
class QGraphicsRectItem;
class QTimer;
class MatrizBloques;
class Paleta;
class Pelota;

class Juego : public QGraphicsView
{
    Q_OBJECT

public:
    explicit Juego(QWidget *parent = nullptr);
    ~Juego();

    void reiniciar();

protected:
    void keyPressEvent(QKeyEvent *e) override;
    void keyReleaseEvent(QKeyEvent *e) override;
    void mouseMoveEvent(QMouseEvent *e) override;
    void mousePressEvent(QMouseEvent *e) override;

private slots:
    void actualizar();

private:
    enum Estado { ESPERANDO, JUGANDO, ENTRE_RONDAS, FIN };

    void crearEscenario();
    void actualizarHUD();
    void cargarRonda();
    int elegirPreset() const;
    void nuevaPelotaPegada();
    void lanzar();
    void detener(Estado nuevoEstado, const QString &titulo, const QString &ayuda);
    void simularPelota(double dt);

    QGraphicsScene *escena = nullptr;
    MatrizBloques *matriz = nullptr;
    Paleta *paleta = nullptr;
    Pelota *pelota = nullptr;
    QTimer *timer = nullptr;
    QElapsedTimer reloj;

    Estado estado = ESPERANDO;
    int vidas = 0;
    int puntos = 0;
    int ronda = 0;
    int preset = -1;
    bool verVector = true;

    QGraphicsSimpleTextItem *txtVidas = nullptr;
    QGraphicsSimpleTextItem *txtRonda = nullptr;
    QGraphicsSimpleTextItem *txtPuntos = nullptr;
    QGraphicsRectItem *velo = nullptr;
    QGraphicsSimpleTextItem *mensaje = nullptr;
};

#endif