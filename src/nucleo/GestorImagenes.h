#ifndef GESTORIMAGENES_H
#define GESTORIMAGENES_H

#include <QPixmap>
#include <QString>

/**
 * Carga las imágenes que indica Assets.h. Es el único lugar que sabe encontrar
 * archivos de imagen; el resto del juego solo pregunta "¿hay imagen para esto?".
 *
 * Si la imagen no existe o está dañada devuelve un QPixmap nulo (isNull()), y
 * quien la pidió dibuja su gráfico por defecto. Nunca falla ni lanza errores.
 *
 * Las imágenes se guardan en una memoria caché para no leer el disco en cada
 * fotograma (también se recuerda cuáles no existen). Solo se usa desde el hilo
 * principal, porque QPixmap no se puede usar en hilos secundarios.
 */
class GestorImagenes
{
public:
    /** Imagen lista para usar, o un QPixmap nulo si no hay. */
    static QPixmap cargar(const char *direccion);

    /** Ruta de archivo real (con "/") si la imagen existe, o texto vacío. Sirve para las hojas de estilo. */
    static QString rutaDeArchivo(const char *direccion);

    static bool existe(const char *direccion) { return !cargar(direccion).isNull(); }

    /** Olvida lo cargado (por si el usuario agrega imágenes con el juego abierto). */
    static void vaciarCache();

private:
    static QString resolver(const QString &direccion);
};

#endif
