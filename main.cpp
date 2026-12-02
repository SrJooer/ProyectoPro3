#include "Tema.h"
#include "VentanaPrincipal.h"

#include <QApplication>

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

    VentanaPrincipal ventana;
    ventana.show();

    return app.exec();
}
