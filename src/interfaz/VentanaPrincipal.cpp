#include "VentanaPrincipal.h"
#include "Ajustes.h"
#include "Constantes.h"
#include "GestorAudio.h"
#include "GestorPuntajes.h"
#include "Juego.h"
#include "MenuJuego.h"
#include "MenuPrincipal.h"
#include "Niveles.h"
#include "PaginaInicioSesion.h"
#include "PaginaRegistro.h"
#include "PantallaAjustes.h"
#include "PantallaNiveles.h"
#include "PantallaRanking.h"
#include "PantallaTutorial.h"

#include <QApplication>
#include <QMessageBox>
#include <QShortcut>

VentanaPrincipal::VentanaPrincipal(QWidget *parent)
    : QStackedWidget(parent)
{
    setWindowTitle("Brick Breaker");
    setMinimumSize(Const::ANCHO, Const::ALTO);
    usuarioActual.username = "Invitado";

    audio = new GestorAudio(this);
    crearPantallas();
    conectarNavegacion();
    aplicarPreferenciasDeAudio();

    // F11 y Alt+Enter alternan pantalla completa en cualquier pantalla (también jugando).
    for (const QKeySequence &atajo : {QKeySequence(Qt::Key_F11), QKeySequence(Qt::ALT | Qt::Key_Return)}) {
        auto *acceso = new QShortcut(atajo, this);
        acceso->setContext(Qt::ApplicationShortcut);
        connect(acceso, &QShortcut::activated, this, [this]() { ponerPantallaCompleta(!isFullScreen()); });
    }

    setCurrentWidget(menuPrincipal);
    audio->reproducirMusica();
}

VentanaPrincipal::~VentanaPrincipal()
{
    // Se libera la partida (y se detiene el hilo de física) antes de que Qt destruya el resto.
    if (juego)
        juego->detener();
}

void VentanaPrincipal::crearPantallas()
{
    menuPrincipal = new MenuPrincipal;
    paginaInicioSesion = new PaginaInicioSesion;
    paginaRegistro = new PaginaRegistro;
    menuJuego = new MenuJuego;
    pantallaNiveles = new PantallaNiveles;
    pantallaRanking = new PantallaRanking;
    pantallaTutorial = new PantallaTutorial;
    pantallaAjustes = new PantallaAjustes(audio);
    juego = new Juego(audio);

    QWidget *pantallas[] = {menuPrincipal, paginaInicioSesion, paginaRegistro, menuJuego, pantallaNiveles,
                            pantallaRanking, pantallaTutorial, pantallaAjustes, juego};
    for (QWidget *pantalla : pantallas)
        addWidget(pantalla);
}

/** Cada pantalla solo emite señales; aquí se decide a dónde lleva cada una. */
void VentanaPrincipal::conectarNavegacion()
{
    // --- Menú principal, sesión y registro ---
    connect(menuPrincipal, &MenuPrincipal::iniciarSesionPresionado, this, [this]() {
        paginaInicioSesion->limpiarCampos();
        setCurrentWidget(paginaInicioSesion);
    });
    connect(menuPrincipal, &MenuPrincipal::registrarsePresionado, this, &VentanaPrincipal::alRegistrarse);
    connect(menuPrincipal, &MenuPrincipal::ajustesPresionado, this, [this]() { abrirDesde(menuPrincipal, pantallaAjustes); });
    connect(menuPrincipal, &MenuPrincipal::salirPresionado, qApp, &QApplication::quit);

    connect(paginaInicioSesion, &PaginaInicioSesion::volverPresionado, this, [this]() { setCurrentWidget(menuPrincipal); });
    connect(paginaInicioSesion, &PaginaInicioSesion::inicioSesionExitoso, this, &VentanaPrincipal::alIniciarSesion);

    connect(paginaRegistro, &PaginaRegistro::volverPresionado, this, [this]() { setCurrentWidget(menuPrincipal); });
    connect(paginaRegistro, &PaginaRegistro::registroExitoso, this, [this]() {
        QMessageBox::information(this, "Registro", "Cuenta creada. Ya puedes iniciar sesión.");
        setCurrentWidget(menuPrincipal);
    });

    // --- Menú del jugador ---
    connect(menuJuego, &MenuJuego::modoHistoriaPresionado, this, [this]() {
        pantallaNiveles->establecerUsuario(usuarioActual.username);
        setCurrentWidget(pantallaNiveles);
    });
    connect(menuJuego, &MenuJuego::modoLibrePresionado, this, [this]() {
        setCurrentWidget(juego);
        juego->iniciarModoLibre();
    });
    connect(menuJuego, &MenuJuego::continuarPresionado, this, &VentanaPrincipal::alContinuarPartida);
    connect(menuJuego, &MenuJuego::rankingPresionado, this, [this]() {
        pantallaRanking->actualizar();
        setCurrentWidget(pantallaRanking);
    });
    connect(menuJuego, &MenuJuego::tutorialPresionado, this, [this]() { setCurrentWidget(pantallaTutorial); });
    connect(menuJuego, &MenuJuego::ajustesPresionado, this, [this]() { abrirDesde(menuJuego, pantallaAjustes); });
    connect(menuJuego, &MenuJuego::cerrarSesionPresionado, this, &VentanaPrincipal::alCerrarSesion);

    // --- Pantallas secundarias ---
    connect(pantallaNiveles, &PantallaNiveles::nivelElegido, this, &VentanaPrincipal::alElegirNivel);
    connect(pantallaNiveles, &PantallaNiveles::volverPresionado, this, &VentanaPrincipal::mostrarMenuDelJugador);
    connect(pantallaRanking, &PantallaRanking::volverPresionado, this, &VentanaPrincipal::mostrarMenuDelJugador);
    connect(pantallaTutorial, &PantallaTutorial::volverPresionado, this, &VentanaPrincipal::mostrarMenuDelJugador);
    connect(pantallaAjustes, &PantallaAjustes::pantallaCompletaCambiada, this, &VentanaPrincipal::ponerPantallaCompleta);
    connect(pantallaAjustes, &PantallaAjustes::volverPresionado, this, [this]() {
        if (pantallaAnterior == menuJuego)
            mostrarMenuDelJugador();
        else
            setCurrentWidget(menuPrincipal);
    });

    // --- Juego ---
    connect(juego, &Juego::volverAlMenu, this, &VentanaPrincipal::alVolverDelJuego);
    connect(juego, &Juego::guardarPartidaSolicitado, this, &VentanaPrincipal::alGuardarPartida);
    connect(juego, &Juego::nivelCompletado, this, &VentanaPrincipal::alCompletarNivel);
    connect(juego, &Juego::partidaPerdida, this, &VentanaPrincipal::alPerderPartida);
    connect(juego, &Juego::modoLibreTerminado, this, &VentanaPrincipal::alTerminarModoLibre);
}

/** Aplica al audio lo que el jugador dejó guardado la última vez. */
void VentanaPrincipal::aplicarPreferenciasDeAudio()
{
    const PreferenciasAudio preferencias = Ajustes::cargarAudio();
    audio->fijarVolumenMusica(preferencias.volumenMusica / 100.0f);
    audio->fijarVolumenEfectos(preferencias.volumenEfectos / 100.0f);
    audio->silenciar(preferencias.silencio);
    if (!preferencias.cancion.isEmpty())
        audio->cambiarCancion(preferencias.cancion);
    pantallaAjustes->actualizar();
}

void VentanaPrincipal::ponerPantallaCompleta(bool activa)
{
    if (activa)
        showFullScreen();
    else
        showMaximized();
    pantallaAjustes->mostrarPantallaCompleta(activa);
}

void VentanaPrincipal::abrirDesde(QWidget *origen, QWidget *destino)
{
    pantallaAnterior = origen;
    pantallaAjustes->actualizar();
    pantallaAjustes->mostrarPantallaCompleta(isFullScreen());
    setCurrentWidget(destino);
}

void VentanaPrincipal::mostrarMenuDelJugador()
{
    menuJuego->establecerUsuario(usuarioActual,
                                 GestorPuntajes::mejorPuntajeDe(usuarioActual.username, Niveles::NIVEL_MODO_LIBRE));
    menuJuego->mostrarBotonContinuar(GestorPartidas::existe(usuarioActual.username));
    setCurrentWidget(menuJuego);
}

// =============================================================================
// Sesión
// =============================================================================

void VentanaPrincipal::alRegistrarse()
{
    paginaRegistro->limpiarCampos();
    setCurrentWidget(paginaRegistro);
}

void VentanaPrincipal::alIniciarSesion(const Usuario &usuario)
{
    usuarioActual = usuario;
    mostrarMenuDelJugador();
}

void VentanaPrincipal::alCerrarSesion()
{
    usuarioActual = Usuario{"Invitado", 0};
    setCurrentWidget(menuPrincipal);
}

// =============================================================================
// Partida
// =============================================================================

void VentanaPrincipal::alElegirNivel(int numeroNivel)
{
    setCurrentWidget(juego);
    juego->iniciarNivel(numeroNivel);
}

void VentanaPrincipal::alContinuarPartida()
{
    PartidaGuardada guardada;
    if (!GestorPartidas::cargar(usuarioActual.username, guardada)) {
        QMessageBox::warning(this, "Continuar partida", "No se pudo leer la partida guardada.");
        mostrarMenuDelJugador();
        return;
    }
    setCurrentWidget(juego);
    juego->continuarPartida(guardada);
}

void VentanaPrincipal::alGuardarPartida(const PartidaGuardada &partida)
{
    if (!GestorPartidas::guardar(usuarioActual.username, partida))
        QMessageBox::warning(this, "Guardar partida", "No se pudo guardar la partida.");
}

void VentanaPrincipal::registrarResultado(int nivel, int puntos, int segundosUsados, bool completado, int oleada)
{
    RegistroPuntaje registro;
    registro.usuario = usuarioActual.username;
    registro.nivel = nivel;
    registro.puntos = puntos;
    registro.segundos = segundosUsados;
    registro.completado = completado;
    registro.oleada = oleada;
    GestorPuntajes::registrar(registro);

    // El récord de la cuenta es el del modo historia; el del modo libre se calcula desde puntajes.txt.
    if (nivel != Niveles::NIVEL_MODO_LIBRE && GestorUsuarios::actualizarPuntos(usuarioActual.username, puntos))
        usuarioActual.puntos = std::max(usuarioActual.puntos, puntos);
}

void VentanaPrincipal::alCompletarNivel(int nivel, int puntos, int segundosUsados)
{
    registrarResultado(nivel, puntos, segundosUsados, true);
}

void VentanaPrincipal::alPerderPartida(int nivel, int puntos, int segundosUsados)
{
    registrarResultado(nivel, puntos, segundosUsados, false);
}

/** El modo libre no se guarda: solo su puntaje entra al ranking (nivel 0 en puntajes.txt). */
void VentanaPrincipal::alTerminarModoLibre(int puntos, int segundosJugados, int oleada)
{
    registrarResultado(Niveles::NIVEL_MODO_LIBRE, puntos, segundosJugados, false, oleada);
}

void VentanaPrincipal::alVolverDelJuego()
{
    mostrarMenuDelJugador();
}
