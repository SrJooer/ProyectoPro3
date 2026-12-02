#include "RutasApp.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QStandardPaths>

namespace RutasApp {

QString carpetaDatos()
{
    const QString ruta = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(ruta);
    return ruta;
}

QString archivoDatos(const QString &nombre)
{
    const QString destino = QDir(carpetaDatos()).filePath(nombre);
    const QString antiguo = QDir(QCoreApplication::applicationDirPath()).filePath(nombre);
    if (!QFile::exists(destino) && QFile::exists(antiguo))
        QFile::copy(antiguo, destino);
    return destino;
}

QString carpetaMusica()
{
    return QDir(QCoreApplication::applicationDirPath()).filePath("Recursos/Musica");
}

}
