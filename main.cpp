#include "Constantes.h"
#include "Tema.h"
#include "VentanaPrincipal.h"

#include <QApplication>
#include <QScreen>

#include <algorithm>

/**
 * Punto de entrada. Solo crea la aplicación y la ventana principal; toda la
 * lógica (pantallas, audio, partida) vive en sus propias clases.
 */
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QApplication::setOrganizationName("UNITEC-Programacion3");
    QApplication::setApplicationName("BrickBreaker");
    Tema::cargarFuentePersonalizada();

    // La interfaz se diseñó para 800x600. Se calcula cuánto hay que agrandarla para que
    // ocupe la pantalla. El 0.94 deja un pequeño margen para que también quepa en modo
    // ventana (maximizada, con la barra de tareas y la barra de título).
    if (const QScreen *pantalla = QGuiApplication::primaryScreen()) {
        const QSize tamano = pantalla->size();
        const double factor = std::min(tamano.width() / double(Const::ANCHO), tamano.height() / double(Const::ALTO));
        Tema::configurarEscala(factor * 0.94);
    }

    VentanaPrincipal ventana;
    ventana.showFullScreen();

    return app.exec();
}
