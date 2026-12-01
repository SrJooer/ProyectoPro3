#include "GestorUsuarios.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QStringList>
#include <QTextStream>

QString GestorUsuarios::rutaArchivo()
{
    return QDir(QCoreApplication::applicationDirPath()).filePath("usuarios.txt");
}

std::vector<Usuario> GestorUsuarios::cargarUsuarios()
{
    std::vector<Usuario> lista;
    QFile archivo(rutaArchivo());
    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text))
        return lista;

    QTextStream in(&archivo);
    while (!in.atEnd()) {
        const QString linea = in.readLine().trimmed();
        if (linea.isEmpty())
            continue;

        const QStringList partes = linea.split('|');
        if (partes.size() == 3) {
            Usuario u;
            u.username = partes[0];
            u.contrasena = partes[1];
            u.puntos = partes[2].toInt();
            lista.push_back(u);
        }
    }
    archivo.close();
    return lista;
}

bool GestorUsuarios::existeUsuario(const QString &username)
{
    const std::vector<Usuario> usuarios = cargarUsuarios();
    for (const Usuario &u : usuarios) {
        if (u.username.compare(username, Qt::CaseInsensitive) == 0)
            return true;
    }
    return false;
}

bool GestorUsuarios::registrarUsuario(const QString &username, const QString &contrasena, int puntosIniciales)
{
    if (existeUsuario(username))
        return false;

    QFile archivo(rutaArchivo());
    if (!archivo.open(QIODevice::Append | QIODevice::Text))
        return false;

    QTextStream out(&archivo);
    out << username << "|" << contrasena << "|" << puntosIniciales << "\n";
    archivo.close();
    return true;
}

bool GestorUsuarios::validarLogin(const QString &username, const QString &contrasena, Usuario &usuarioEncontrado)
{
    const std::vector<Usuario> usuarios = cargarUsuarios();
    for (const Usuario &u : usuarios) {
        if (u.username == username && u.contrasena == contrasena) {
            usuarioEncontrado = u;
            return true;
        }
    }
    return false;
}

bool GestorUsuarios::actualizarPuntos(const QString &username, int nuevosPuntos)
{
    std::vector<Usuario> usuarios = cargarUsuarios();
    bool actualizado = false;

    for (Usuario &u : usuarios) {
        if (u.username == username) {
            if (nuevosPuntos > u.puntos)
                u.puntos = nuevosPuntos;
            actualizado = true;
            break;
        }
    }

    if (!actualizado)
        return false;

    QFile archivo(rutaArchivo());
    if (!archivo.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
        return false;

    QTextStream out(&archivo);
    for (const Usuario &u : usuarios)
        out << u.username << "|" << u.contrasena << "|" << u.puntos << "\n";

    archivo.close();
    return true;
}