#include "GestorUsuarios.h"
#include "RutasApp.h"

#include <QCryptographicHash>
#include <QFile>
#include <QList>
#include <QRandomGenerator>
#include <QStringList>
#include <QTextStream>

namespace {

/** Una línea del archivo ya separada en campos. */
struct Registro {
    QString username;
    QString sal;            // vacío = cuenta antigua con contraseña en claro
    QString hash;           // hash SHA-256, o la contraseña en claro en cuentas antiguas
    int puntos = 0;
};

QString archivoUsuarios()
{
    return RutasApp::archivoDatos("usuarios.txt");
}

QString calcularHash(const QString &sal, const QString &contrasena)
{
    const QByteArray datos = (sal + contrasena).toUtf8();
    return QString::fromLatin1(QCryptographicHash::hash(datos, QCryptographicHash::Sha256).toHex());
}

QString generarSal()
{
    return QString::number(QRandomGenerator::global()->generate64(), 16);
}

QList<Registro> leerRegistros()
{
    QList<Registro> registros;
    QFile archivo(archivoUsuarios());
    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text))
        return registros;

    QTextStream entrada(&archivo);
    while (!entrada.atEnd()) {
        const QStringList campos = entrada.readLine().trimmed().split('|');
        Registro registro;
        if (campos.size() == 4) {                 // formato nuevo
            registro = {campos[0], campos[1], campos[2], campos[3].toInt()};
        } else if (campos.size() == 3) {          // formato antiguo: usuario|contraseña|puntos
            registro = {campos[0], QString(), campos[1], campos[2].toInt()};
        } else {
            continue;
        }
        registros.append(registro);
    }
    return registros;
}

bool escribirRegistros(const QList<Registro> &registros)
{
    QFile archivo(archivoUsuarios());
    if (!archivo.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
        return false;

    QTextStream salida(&archivo);
    for (const Registro &registro : registros)
        salida << registro.username << '|' << registro.sal << '|' << registro.hash << '|' << registro.puntos << '\n';
    return true;
}

}

bool GestorUsuarios::existeUsuario(const QString &username)
{
    for (const Registro &registro : leerRegistros()) {
        if (registro.username.compare(username, Qt::CaseInsensitive) == 0)
            return true;
    }
    return false;
}

bool GestorUsuarios::registrarUsuario(const QString &username, const QString &contrasena, int puntosIniciales)
{
    if (existeUsuario(username))
        return false;

    QList<Registro> registros = leerRegistros();
    const QString sal = generarSal();
    registros.append({username, sal, calcularHash(sal, contrasena), puntosIniciales});
    return escribirRegistros(registros);
}

bool GestorUsuarios::validarLogin(const QString &username, const QString &contrasena, Usuario &usuarioEncontrado)
{
    QList<Registro> registros = leerRegistros();
    for (Registro &registro : registros) {
        if (registro.username != username)
            continue;

        const bool esCuentaAntigua = registro.sal.isEmpty();
        const bool correcta = esCuentaAntigua ? (registro.hash == contrasena)
                                              : (registro.hash == calcularHash(registro.sal, contrasena));
        if (!correcta)
            return false;

        if (esCuentaAntigua) {                    // se actualiza a contraseña con hash
            registro.sal = generarSal();
            registro.hash = calcularHash(registro.sal, contrasena);
            escribirRegistros(registros);
        }
        usuarioEncontrado.username = registro.username;
        usuarioEncontrado.puntos = registro.puntos;
        return true;
    }
    return false;
}

bool GestorUsuarios::actualizarPuntos(const QString &username, int nuevosPuntos)
{
    QList<Registro> registros = leerRegistros();
    for (Registro &registro : registros) {
        if (registro.username != username)
            continue;
        if (nuevosPuntos > registro.puntos)
            registro.puntos = nuevosPuntos;
        return escribirRegistros(registros);
    }
    return false;
}

QList<Usuario> GestorUsuarios::listarUsuarios()
{
    QList<Usuario> usuarios;
    for (const Registro &registro : leerRegistros())
        usuarios.append(Usuario{registro.username, registro.puntos});
    return usuarios;
}
