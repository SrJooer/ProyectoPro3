#include "GestorImagenes.h"
#include "RutasApp.h"

#include <QDir>
#include <QFileInfo>
#include <QHash>

namespace {

/** Caché: dirección escrita en Assets.h -> imagen (nula si no existe). */
QHash<QString, QPixmap> &cache()
{
    static QHash<QString, QPixmap> imagenes;
    return imagenes;
}

}

/**
 * Convierte la dirección de Assets.h en algo que Qt pueda abrir:
 *   "qrc:/x.png" y ":/x.png"  -> recurso incrustado
 *   "C:/ruta/x.png"           -> archivo (ruta absoluta)
 *   "juego/x.png"             -> Recursos/Imagenes/juego/x.png junto al .exe
 * Devuelve texto vacío si el archivo no existe.
 */
QString GestorImagenes::resolver(const QString &direccion)
{
    if (direccion.isEmpty())
        return QString();

    if (direccion.startsWith("qrc:/"))
        return QFile::exists(":" + direccion.mid(4)) ? ":" + direccion.mid(4) : QString();
    if (direccion.startsWith(":/"))
        return QFile::exists(direccion) ? direccion : QString();

    const QFileInfo informacion(direccion);
    const QString ruta = informacion.isAbsolute() ? direccion
                                                  : QDir(RutasApp::carpetaImagenes()).filePath(direccion);
    return QFileInfo(ruta).isFile() ? QDir::fromNativeSeparators(ruta) : QString();
}

QString GestorImagenes::rutaDeArchivo(const char *direccion)
{
    if (!direccion)
        return QString();
    const QString ruta = resolver(QString::fromUtf8(direccion));
    // Para hojas de estilo solo sirven archivos reales; los recursos ":/" también se aceptan con ese prefijo.
    return ruta;
}

QPixmap GestorImagenes::cargar(const char *direccion)
{
    if (!direccion)
        return QPixmap();

    const QString clave = QString::fromUtf8(direccion);
    auto encontrada = cache().constFind(clave);
    if (encontrada != cache().constEnd())
        return encontrada.value();

    QPixmap imagen;
    const QString ruta = resolver(clave);
    if (!ruta.isEmpty())
        imagen.load(ruta);              // si el archivo está dañado, queda nula
    cache().insert(clave, imagen);
    return imagen;
}

void GestorImagenes::vaciarCache()
{
    cache().clear();
}
