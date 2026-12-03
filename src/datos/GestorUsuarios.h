#ifndef GESTORUSUARIOS_H
#define GESTORUSUARIOS_H

#include <QList>
#include <QString>

/** Datos públicos de un jugador (la contraseña nunca sale de GestorUsuarios). */
struct Usuario {
    QString username;
    int puntos = 0;      // mejor puntaje
};

/**
 * Cuentas de jugadores guardadas en un archivo de texto (usuarios.txt):
 *     usuario|sal|hash|mejorPuntaje
 * La contraseña no se guarda en claro: se guarda su hash SHA-256 mezclado con
 * una "sal" aleatoria distinta por usuario. Las cuentas antiguas (3 campos, con
 * la contraseña en claro) se siguen aceptando y se actualizan al formato nuevo
 * la primera vez que inician sesión.
 */
class GestorUsuarios
{
public:
    static bool existeUsuario(const QString &username);
    static bool registrarUsuario(const QString &username, const QString &contrasena, int puntosIniciales = 0);
    static bool validarLogin(const QString &username, const QString &contrasena, Usuario &usuarioEncontrado);
    /** Guarda el puntaje solo si supera al mejor que ya tenía el jugador. */
    static bool actualizarPuntos(const QString &username, int nuevosPuntos);
    /** Todos los jugadores registrados (sin contraseñas), en el orden del archivo. */
    static QList<Usuario> listarUsuarios();
};

#endif
