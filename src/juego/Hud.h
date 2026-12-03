#ifndef HUD_H
#define HUD_H

#include <QColor>
#include <QObject>
#include <QString>

class QGraphicsRectItem;
class QGraphicsScene;
class QGraphicsSimpleTextItem;
class QTimer;

/**
 * Textos que se dibujan encima del juego: la barra superior (vidas, nivel,
 * cronómetro, puntos, efectos activos), los avisos breves ("VIDA EXTRA") y
 * el cartel central (pausa, nivel completado, game over).
 * Solo muestra información; no contiene reglas del juego.
 */
class Hud : public QObject
{
    Q_OBJECT

public:
    explicit Hud(QGraphicsScene *escena, QObject *parent = nullptr);
    ~Hud() override;

    void actualizar(int vidas, int nivel, const QString &nombreNivel,
                    int segundosRestantes, int puntos, int multiplicador);

    // ---- Modo libre -----------------------------------------------------------
    /** Muestra u oculta los elementos propios del modo libre (medidor de caos, combo, bajada). */
    void configurarModoLibre(bool activo);
    void actualizarLibre(int vidas, int oleada, int segundosJugados, int puntos, int multiplicador, int combo);
    /** Medidor de caos (0..1), si el caos está activo, y segundos para la próxima bajada. */
    void mostrarCaos(double llenado, bool enCaos, bool permanente, int segundosParaBajar, bool congelado);
    void mostrarEfectos(const QString &texto);
    void mostrarAviso(const QString &texto, const QColor &color);
    void mostrarMensaje(const QString &titulo, const QString &detalle);
    void ocultarMensaje();

private:
    QGraphicsSimpleTextItem *crearTexto(int pixeles, const QColor &color, double z);
    void ocultarAviso();

    QGraphicsScene *escena;
    QGraphicsRectItem *franja = nullptr;
    QGraphicsSimpleTextItem *textoVidas = nullptr;
    QGraphicsSimpleTextItem *textoNivel = nullptr;
    QGraphicsSimpleTextItem *textoPuntos = nullptr;
    QGraphicsSimpleTextItem *textoTiempo = nullptr;
    QGraphicsSimpleTextItem *textoEfectos = nullptr;
    QGraphicsSimpleTextItem *textoAviso = nullptr;
    QGraphicsRectItem *velo = nullptr;
    QGraphicsSimpleTextItem *textoTitulo = nullptr;
    QGraphicsSimpleTextItem *textoDetalle = nullptr;
    QTimer *temporizadorAviso = nullptr;

    // Modo libre
    QGraphicsSimpleTextItem *textoCombo = nullptr;
    QGraphicsRectItem *barraCaos = nullptr;
    QGraphicsRectItem *rellenoCaos = nullptr;
    QGraphicsSimpleTextItem *textoCaos = nullptr;
    QGraphicsSimpleTextItem *textoBajada = nullptr;
    double ultimoLlenado = -1;
    int ultimaBajada = -1;
    int ultimoEstadoCaos = -1;
};

#endif
