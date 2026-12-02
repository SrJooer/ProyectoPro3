#ifndef MENUJUEGO_H
#define MENUJUEGO_H

#include "GestorUsuarios.h"

#include "PantallaBase.h"

class QLabel;
class QPushButton;

/** Menú del jugador con sesión iniciada: jugar, continuar, ranking, tutorial y ajustes. */
class MenuJuego : public PantallaBase
{
    Q_OBJECT

public:
    explicit MenuJuego(QWidget *parent = nullptr);
    void establecerUsuario(const Usuario &usuario);
    void mostrarBotonContinuar(bool visible);

signals:
    void jugarPresionado();
    void continuarPresionado();
    void rankingPresionado();
    void tutorialPresionado();
    void cerrarSesionPresionado();
    void ajustesPresionado();

private:
    QLabel *etiquetaBienvenida = nullptr;
    QLabel *etiquetaRecord = nullptr;
    QPushButton *botonContinuar = nullptr;
};

#endif
