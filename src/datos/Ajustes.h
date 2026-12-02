#ifndef AJUSTES_H
#define AJUSTES_H

#include <QString>

/** Preferencias del jugador (volúmenes, silencio y canción) guardadas en ajustes.ini. */
struct PreferenciasAudio {
    int volumenMusica = 40;        // 0..100
    int volumenEfectos = 70;       // 0..100
    bool silencio = false;
    QString cancion;               // ruta del archivo; vacío = la de por defecto
};

namespace Ajustes {

PreferenciasAudio cargarAudio();
void guardarAudio(const PreferenciasAudio &preferencias);

}

#endif
