#include "GestorPuntajes.h"
#include "RutasApp.h"

#include <QDateTime>
#include <QFile>
#include <QStringList>
#include <QTextStream>

#include <algorithm>

namespace {
QString archivoPuntajes()
{
    return RutasApp::archivoDatos("puntajes.txt");
}
}

QList<RegistroPuntaje> GestorPuntajes::leerTodos()
{
    QList<RegistroPuntaje> registros;
    QFile archivo(archivoPuntajes());
    if (!archivo.open(QIODevice::ReadOnly | QIODevice::Text))
        return registros;

    QTextStream entrada(&archivo);
    while (!entrada.atEnd()) {
        const QStringList campos = entrada.readLine().trimmed().split('|');
        if (campos.size() != 6 && campos.size() != 7)      // 6 = formato antiguo, sin oleada
            continue;
        RegistroPuntaje registro;
        registro.usuario = campos[0];
        registro.nivel = campos[1].toInt();
        registro.puntos = campos[2].toInt();
        registro.segundos = campos[3].toInt();
        registro.completado = campos[4] == "1";
        registro.fecha = campos[5];
        registro.oleada = campos.size() == 7 ? campos[6].toInt() : 0;
        registros.append(registro);
    }
    return registros;
}

void GestorPuntajes::registrar(const RegistroPuntaje &registro)
{
    QFile archivo(archivoPuntajes());
    if (!archivo.open(QIODevice::Append | QIODevice::Text))
        return;

    QTextStream salida(&archivo);
    const QString fecha = registro.fecha.isEmpty() ? QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm")
                                                   : registro.fecha;
    salida << registro.usuario << '|' << registro.nivel << '|' << registro.puntos << '|' << registro.segundos
           << '|' << (registro.completado ? 1 : 0) << '|' << fecha << '|' << registro.oleada << '\n';
}

QList<RegistroPuntaje> GestorPuntajes::mejoresPuntajes(int cantidad)
{
    QList<RegistroPuntaje> registros = leerTodos();
    std::sort(registros.begin(), registros.end(),
              [](const RegistroPuntaje &a, const RegistroPuntaje &b) { return a.puntos > b.puntos; });
    return registros.mid(0, cantidad);
}

QList<RegistroPuntaje> GestorPuntajes::mejoresTiempos(int nivel, int cantidad)
{
    QList<RegistroPuntaje> completados;
    for (const RegistroPuntaje &registro : leerTodos()) {
        if (registro.completado && registro.nivel == nivel)
            completados.append(registro);
    }
    std::sort(completados.begin(), completados.end(),
              [](const RegistroPuntaje &a, const RegistroPuntaje &b) { return a.segundos < b.segundos; });
    return completados.mid(0, cantidad);
}

int GestorPuntajes::mejorPuntajeDe(const QString &usuario, int nivel)
{
    int mejor = -1;
    for (const RegistroPuntaje &registro : leerTodos()) {
        if (registro.usuario == usuario && registro.nivel == nivel)
            mejor = std::max(mejor, registro.puntos);
    }
    return mejor;
}

int GestorPuntajes::mejorTiempoDe(const QString &usuario, int nivel)
{
    int mejor = -1;
    for (const RegistroPuntaje &registro : leerTodos()) {
        if (!registro.completado || registro.usuario != usuario || registro.nivel != nivel)
            continue;
        if (mejor < 0 || registro.segundos < mejor)
            mejor = registro.segundos;
    }
    return mejor;
}

/**
 * Recorre el archivo UNA vez y acumula lo mejor de cada jugador de la lista.
 * Los usuarios que nunca jugaron aparecen igual, con todo en 0.
 */
QList<ResumenJugador> GestorPuntajes::resumenDe(const QStringList &usuarios)
{
    QList<ResumenJugador> resumenes;
    for (const QString &usuario : usuarios) {
        ResumenJugador resumen;
        resumen.usuario = usuario;
        resumenes.append(resumen);
    }

    for (const RegistroPuntaje &registro : leerTodos()) {
        for (ResumenJugador &resumen : resumenes) {
            if (resumen.usuario.compare(registro.usuario, Qt::CaseInsensitive) != 0)
                continue;
            ++resumen.partidas;
            if (registro.nivel == 0) {
                resumen.mejorLibre = std::max(resumen.mejorLibre, registro.puntos);
                resumen.oleadaMaxima = std::max(resumen.oleadaMaxima, registro.oleada);
            } else {
                resumen.mejorHistoria = std::max(resumen.mejorHistoria, registro.puntos);
                if (registro.completado)
                    resumen.nivelMaximo = std::max(resumen.nivelMaximo, registro.nivel);
            }
            break;
        }
    }
    return resumenes;
}
