#ifndef RUTASAPP_H
#define RUTASAPP_H

#include <QString>

/**
 * Dónde guarda y busca el juego sus archivos. Los datos del jugador van en la carpeta
 * del usuario (AppData en Windows) y no junto al .exe, porque si el juego se instala
 * en "Archivos de programa" esa carpeta suele ser de solo lectura. Los recursos
 * (música, imágenes, fuentes) sí se buscan junto al .exe.
 */
namespace RutasApp {

/** Carpeta de datos del juego (se crea si no existe). */
QString carpetaDatos();

/** Ruta completa de un archivo de datos. Si existía junto al .exe (versión anterior) se copia a la carpeta de datos. */
QString archivoDatos(const QString &nombre);

/** Recursos junto al ejecutable: Recursos/, Recursos/Musica, Recursos/Imagenes, Recursos/Fuentes y Recursos/Videos. */
QString carpetaRecursos();
QString carpetaMusica();
QString carpetaImagenes();
QString carpetaFuentes();
QString carpetaVideos();

}

#endif
