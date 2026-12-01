#ifndef GESTORUSUARIOS_H
#define GESTORUSUARIOS_H

#include <QString>
#include <vector>

struct Usuario {
    QString username;
    QString contrasena;
    int puntos;
};

class GestorUsuarios
{
public:
    static std::vector<Usuario> cargarUsuarios();
    static bool existeUsuario(const QString &username);
    static bool registrarUsuario(const QString &username, const QString &contrasena, int puntosIniciales = 0);
    static bool validarLogin(const QString &username, const QString &contrasena, Usuario &usuarioEncontrado);
    static bool actualizarPuntos(const QString &username, int nuevosPuntos);

private:
    static QString rutaArchivo();
};

#endif