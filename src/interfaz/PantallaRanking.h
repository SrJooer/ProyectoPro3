#ifndef PANTALLARANKING_H
#define PANTALLARANKING_H

#include <QWidget>

class QLabel;
class QTableWidget;

/** Tabla de posiciones: los mejores puntajes y los mejores tiempos de cada nivel. */
class PantallaRanking : public QWidget
{
    Q_OBJECT

public:
    explicit PantallaRanking(QWidget *parent = nullptr);
    /** Vuelve a leer el archivo de puntajes y redibuja las tablas. */
    void actualizar();

signals:
    void volverPresionado();

private:
    QTableWidget *tablaPuntajes = nullptr;
    QLabel *etiquetaTiempos = nullptr;
};

#endif
