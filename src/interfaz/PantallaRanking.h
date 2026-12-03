#ifndef PANTALLARANKING_H
#define PANTALLARANKING_H

#include "GestorPuntajes.h"
#include "PantallaBase.h"

#include <QList>

class QLabel;
class QPushButton;
class QTableWidget;

/**
 * Ranking: TODOS los jugadores registrados (aunque no hayan jugado) con su mejor
 * puntaje del modo historia y del modo libre, más los mejores tiempos de cada nivel.
 * Un botón alterna el orden de la tabla entre modo historia y modo libre.
 */
class PantallaRanking : public PantallaBase
{
    Q_OBJECT

public:
    explicit PantallaRanking(QWidget *parent = nullptr);
    /** Vuelve a leer los archivos de usuarios y puntajes y redibuja las tablas. */
    void actualizar();

signals:
    void volverPresionado();

private:
    void llenarTabla();

    QTableWidget *tablaJugadores = nullptr;
    QLabel *etiquetaOrden = nullptr;
    QPushButton *botonOrden = nullptr;
    QLabel *etiquetaTiempos = nullptr;
    QList<ResumenJugador> jugadores;
    bool ordenPorLibre = false;
};

#endif
