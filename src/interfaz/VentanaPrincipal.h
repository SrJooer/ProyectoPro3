#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H

#include "GestorPartidas.h"
#include "GestorUsuarios.h"

#include <QStackedWidget>

class GestorAudio;
class Juego;
class MenuJuego;
class MenuPrincipal;
class PaginaInicioSesion;
class PaginaRegistro;
class PantallaAjustes;
class PantallaNiveles;
class PantallaRanking;
class PantallaTutorial;

/**
 * La ventana de la aplicación. Es un QStackedWidget: muestra una pantalla a la vez
 * (menú, sesión, niveles, juego...) y decide a cuál ir cuando el usuario pulsa algo.
 * Arranca en pantalla completa; F11 (o Alt+Enter, o la casilla de Ajustes) la alterna
 * con una ventana maximizada.
 * También es el único lugar que une las pantallas con los archivos de datos
 * (guardar puntajes, partidas, preferencias de audio).
 */
class VentanaPrincipal : public QStackedWidget
{
    Q_OBJECT

public:
    explicit VentanaPrincipal(QWidget *parent = nullptr);
    ~VentanaPrincipal() override;

private slots:
    void alIniciarSesion(const Usuario &usuario);
    void alCerrarSesion();
    void alRegistrarse();
    void alElegirNivel(int numeroNivel);
    void alContinuarPartida();
    void alGuardarPartida(const PartidaGuardada &partida);
    void alCompletarNivel(int nivel, int puntos, int segundosUsados);
    void alPerderPartida(int nivel, int puntos, int segundosUsados);
    void alTerminarModoLibre(int puntos, int segundosJugados, int oleada);
    void alVolverDelJuego();

private:
    void crearPantallas();
    void conectarNavegacion();
    void aplicarPreferenciasDeAudio();
    void abrirDesde(QWidget *origen, QWidget *destino);
    void mostrarMenuDelJugador();
    void registrarResultado(int nivel, int puntos, int segundosUsados, bool completado, int oleada = 0);
    void ponerPantallaCompleta(bool activa);

    GestorAudio *audio = nullptr;
    Usuario usuarioActual;
    QWidget *pantallaAnterior = nullptr;   // a dónde regresa "Volver" en Ajustes

    MenuPrincipal *menuPrincipal = nullptr;
    PaginaInicioSesion *paginaInicioSesion = nullptr;
    PaginaRegistro *paginaRegistro = nullptr;
    MenuJuego *menuJuego = nullptr;
    PantallaNiveles *pantallaNiveles = nullptr;
    PantallaRanking *pantallaRanking = nullptr;
    PantallaTutorial *pantallaTutorial = nullptr;
    PantallaAjustes *pantallaAjustes = nullptr;
    Juego *juego = nullptr;
};

#endif
