#ifndef MENUENPARTIDA_H
#define MENUENPARTIDA_H

#include <QWidget>

class QLabel;
class QPushButton;
class QVBoxLayout;

/**
 * Menú con botones que aparece encima del juego: pausa, nivel completado, derrota y
 * victoria. Usa los mismos títulos y botones que el resto de la aplicación (Tema), así
 * todas las pantallas tienen la misma estética.
 * Solo muestra y emite señales; las reglas siguen en Partida.
 */
class MenuEnPartida : public QWidget
{
    Q_OBJECT

public:
    enum class Modo { Pausa, NivelCompletado, Derrota, Victoria };

    explicit MenuEnPartida(QWidget *parent = nullptr);
    /** En el modo libre no se puede guardar y "reiniciar" empieza una partida nueva. */
    void configurarModoLibre(bool activo);
    void mostrar(Modo modo, const QString &titulo, const QString &detalle);

signals:
    void continuarPresionado();
    void reiniciarPresionado();
    void guardarPresionado();
    void siguientePresionado();
    void menuPresionado();

protected:
    void paintEvent(QPaintEvent *evento) override;
    void mousePressEvent(QMouseEvent *evento) override;

private:
    QVBoxLayout *columna = nullptr;
    QLabel *tituloActual = nullptr;
    QLabel *etiquetaDetalle = nullptr;
    QPushButton *botonContinuar = nullptr;
    QPushButton *botonReiniciar = nullptr;
    QPushButton *botonGuardar = nullptr;
    QPushButton *botonSiguiente = nullptr;
    QPushButton *botonMenu = nullptr;
    bool modoLibre = false;
};

#endif
