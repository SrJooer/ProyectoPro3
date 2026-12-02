#include "Ajustes.h"
#include "RutasApp.h"

#include <QDir>
#include <QSettings>

namespace {
QSettings abrir()
{
    return QSettings(QDir(RutasApp::carpetaDatos()).filePath("ajustes.ini"), QSettings::IniFormat);
}
}

namespace Ajustes {

PreferenciasAudio cargarAudio()
{
    QSettings archivo = abrir();
    PreferenciasAudio preferencias;
    preferencias.volumenMusica = archivo.value("audio/volumenMusica", preferencias.volumenMusica).toInt();
    preferencias.volumenEfectos = archivo.value("audio/volumenEfectos", preferencias.volumenEfectos).toInt();
    preferencias.silencio = archivo.value("audio/silencio", preferencias.silencio).toBool();
    preferencias.cancion = archivo.value("audio/cancion").toString();
    return preferencias;
}

void guardarAudio(const PreferenciasAudio &preferencias)
{
    QSettings archivo = abrir();
    archivo.setValue("audio/volumenMusica", preferencias.volumenMusica);
    archivo.setValue("audio/volumenEfectos", preferencias.volumenEfectos);
    archivo.setValue("audio/silencio", preferencias.silencio);
    archivo.setValue("audio/cancion", preferencias.cancion);
}

}
