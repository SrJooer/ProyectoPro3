#include <QApplication>
#include <QMessageBox>
#include <QStackedWidget>
#include <QThread>
#include <QUrl>
#include "Constantes.h"
#include "gestorusuarios.h"
#include "HiloMusica.h"
#include "Juego.h"
#include "MenuJuego.h"
#include "MenuPrincipal.h"
#include "PaginaInicioSesion.h"
#include "paginaregistro.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    auto *hiloAudio = new QThread(&app);
    auto *musica = new HiloMusica(QUrl("qrc:/new/audio/Recursos/Musica BrickBreaker.mp3"), 0.4f);
    musica->moveToThread(hiloAudio);

    QObject::connect(hiloAudio, &QThread::started, musica, &HiloMusica::iniciar);
    QObject::connect(&app, &QApplication::aboutToQuit, [&]() {
        QMetaObject::invokeMethod(musica, "detener", Qt::BlockingQueuedConnection);
        hiloAudio->quit();
        hiloAudio->wait();
    });
    QObject::connect(hiloAudio, &QThread::finished, musica, &QObject::deleteLater);

    hiloAudio->start();

    QStackedWidget ventana;
    ventana.setWindowTitle("Brick Breaker");
    ventana.setFixedSize(Const::ANCHO, Const::ALTO);

    auto *menu = new MenuPrincipal();
    auto *inicioSesion = new PaginaInicioSesion();
    auto *registro = new PaginaRegistro();
    auto *menuJuego = new MenuJuego();
    auto *juego = new Juego();

    Usuario usuarioActual{"Invitado", "", 0};

    ventana.addWidget(menu);
    ventana.addWidget(inicioSesion);
    ventana.addWidget(registro);
    ventana.addWidget(menuJuego);
    ventana.addWidget(juego);

    QObject::connect(menu, &MenuPrincipal::iniciarSesionPresionado, [&]() {
        inicioSesion->limpiarCampos();
        ventana.setCurrentWidget(inicioSesion);
    });

    QObject::connect(inicioSesion, &PaginaInicioSesion::volverPresionado, [&]() {
        ventana.setCurrentWidget(menu);
    });

    QObject::connect(inicioSesion, &PaginaInicioSesion::inicioSesionExitoso, [&](const Usuario &usuario) {
        usuarioActual = usuario;
        menuJuego->establecerUsuario(usuarioActual);
        ventana.setCurrentWidget(menuJuego);
    });

    QObject::connect(menuJuego, &MenuJuego::jugarPresionado, [&]() {
        juego->reiniciar();
        ventana.setCurrentWidget(juego);
        juego->setFocus();
    });

    QObject::connect(menuJuego, &MenuJuego::rankingPresionado, [&]() {
        QMessageBox::information(&ventana, "Ranking", "Pantalla de ranking pendiente.");
    });

    QObject::connect(menuJuego, &MenuJuego::tutorialPresionado, [&]() {
        QMessageBox::information(&ventana, "Tutorial", "Pantalla de tutorial pendiente.");
    });

    QObject::connect(menuJuego, &MenuJuego::cerrarSesionPresionado, [&]() {
        usuarioActual = Usuario{"Invitado", "", 0};
        ventana.setCurrentWidget(menu);
    });

    QObject::connect(menuJuego, &MenuJuego::ajustesPresionado, [&]() {
        QMessageBox::information(&ventana, "Ajustes", "Pantalla de ajustes pendiente.");
    });

    QObject::connect(menu, &MenuPrincipal::registrarsePresionado, [&]() {
        registro->limpiarCampos();
        ventana.setCurrentWidget(registro);
    });

    QObject::connect(registro, &PaginaRegistro::volverPresionado, [&]() {
        ventana.setCurrentWidget(menu);
    });

    QObject::connect(registro, &PaginaRegistro::registroExitoso, [&]() {
        QMessageBox::information(&ventana, "Registro", "Usuario guardado exitosamente.");
        ventana.setCurrentWidget(menu);
    });

    QObject::connect(menu, &MenuPrincipal::ajustesPresionado, [&]() {
        QMessageBox::information(&ventana, "Ajustes", "Pantalla de ajustes pendiente.");
    });

    QObject::connect(menu, &MenuPrincipal::salirPresionado, &app, &QApplication::quit);

    ventana.setCurrentWidget(menu);
    ventana.show();

    return app.exec();
}