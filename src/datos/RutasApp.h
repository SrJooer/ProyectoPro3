#ifndef RUTASAPP_H
#define RUTASAPP_H

#include <QString>

/**
 * Dónde guarda el juego sus archivos. Se usa la carpeta de datos del usuario
 * (AppData en Windows) y no la carpeta del .exe, porque si el juego se instala
 * en "Archivos de programa" esa carpeta suele ser de solo lectura.
 */
namespace RutasApp {

/** Carpeta de datos del juego (se crea si no existe). */
QString carpetaDatos();

/** Ruta completa de un archivo de datos. Si existía junto al .exe (versión anterior) se copia a la carpeta de datos. */
QString archivoDatos(const QString &nombre);

/** Carpeta Recursos/Musica junto al ejecutable. */
QString carpetaMusica();

}

#endif
