#ifndef PANTALLANIVELES_H
#define PANTALLANIVELES_H

#include "Niveles.h"

#include <QString>
#include "PantallaBase.h"

class QLabel;

/** Selector de niveles: muestra los 3 niveles con su descripción y los récords del jugador. */
class PantallaNiveles : public PantallaBase
{
    Q_OBJECT

public:
    explicit PantallaNiveles(QWidget *parent = nullptr);
    /** Actualiza los récords que se muestran para este jugador. */
    void establecerUsuario(const QString &nombreUsuario);

signals:
    void nivelElegido(int numeroNivel);
    void volverPresionado();

private:
    QLabel *etiquetasRecord[Niveles::TOTAL] = {};
};

#endif
