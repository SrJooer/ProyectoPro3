#include "GestorPartidas.h"
#include "RutasApp.h"

#include <QCryptographicHash>
#include <QDataStream>
#include <QFile>

namespace {
constexpr quint32 FIRMA_ARCHIVO = 0x42424B31;   // "BBK1": identifica el formato
}

/** El nombre del archivo usa un hash del usuario para no tener caracteres raros en la ruta. */
QString GestorPartidas::rutaArchivo(const QString &usuario)
{
    const QByteArray huella = QCryptographicHash::hash(usuario.toUtf8(), QCryptographicHash::Sha1).toHex().left(12);
    return RutasApp::archivoDatos(QString("partida_%1.dat").arg(QString::fromLatin1(huella)));
}

bool GestorPartidas::guardar(const QString &usuario, const PartidaGuardada &partida)
{
    QFile archivo(rutaArchivo(usuario));
    if (!archivo.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;

    QDataStream salida(&archivo);
    salida.setVersion(QDataStream::Qt_6_0);
    salida << FIRMA_ARCHIVO << qint32(partida.nivel) << qint32(partida.vidas) << qint32(partida.puntos)
           << qint32(partida.segundosRestantes) << qint32(partida.segundosUsados);
    for (int fila = 0; fila < Const::FILAS; ++fila) {
        for (int columna = 0; columna < Const::COLUMNAS; ++columna)
            salida << qint32(partida.tipos[fila][columna]) << qint32(partida.golpes[fila][columna]);
    }
    return salida.status() == QDataStream::Ok;
}

bool GestorPartidas::cargar(const QString &usuario, PartidaGuardada &partida)
{
    QFile archivo(rutaArchivo(usuario));
    if (!archivo.open(QIODevice::ReadOnly))
        return false;

    QDataStream entrada(&archivo);
    entrada.setVersion(QDataStream::Qt_6_0);

    quint32 firma = 0;
    qint32 nivel, vidas, puntos, segundosRestantes, segundosUsados;
    entrada >> firma;
    if (firma != FIRMA_ARCHIVO)
        return false;

    entrada >> nivel >> vidas >> puntos >> segundosRestantes >> segundosUsados;
    PartidaGuardada leida;
    leida.nivel = nivel;
    leida.vidas = vidas;
    leida.puntos = puntos;
    leida.segundosRestantes = segundosRestantes;
    leida.segundosUsados = segundosUsados;
    for (int fila = 0; fila < Const::FILAS; ++fila) {
        for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
            qint32 tipo, golpes;
            entrada >> tipo >> golpes;
            leida.tipos[fila][columna] = tipo;
            leida.golpes[fila][columna] = golpes;
        }
    }
    if (entrada.status() != QDataStream::Ok)
        return false;

    partida = leida;
    return true;
}

bool GestorPartidas::existe(const QString &usuario)
{
    return QFile::exists(rutaArchivo(usuario));
}

void GestorPartidas::borrar(const QString &usuario)
{
    QFile::remove(rutaArchivo(usuario));
}
