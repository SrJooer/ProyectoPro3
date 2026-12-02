#ifndef PANTALLATUTORIAL_H
#define PANTALLATUTORIAL_H

#include <QWidget>

/** Explica los controles, los tipos de bloque y los power-ups. */
class PantallaTutorial : public QWidget
{
    Q_OBJECT

public:
    explicit PantallaTutorial(QWidget *parent = nullptr);

signals:
    void volverPresionado();
};

#endif
