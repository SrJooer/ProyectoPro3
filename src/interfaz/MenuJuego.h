#ifndef MENUJUEGO_H
#define MENUJUEGO_H

#include "GestorUsuarios.h"

#include "PantallaBase.h"

class QLabel;
class QPushButton;

/** Menú del jugador con sesión iniciada: modo historia, modo libre, continuar, ranking, tutorial y ajustes. */
class MenuJuego : public PantallaBase
{
    Q_OBJECT

public:
    explicit MenuJuego(QWidget *parent = nullptr);
    /** "recordLibre" es el mejor puntaje del jugador en el modo libre (-1 si no ha jugado). */
    void establecerUsuario(const Usuario &usuario, int recordLibre);
    void mostrarBotonContinuar(bool visible);

signals:
    void modoHistoriaPresionado();
    void modoLibrePresionado();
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
