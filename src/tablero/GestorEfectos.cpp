#include "GestorEfectos.h"
#include "Constantes.h"

#include <cmath>

GestorEfectos::~GestorEfectos()
{
    deshacerTodos();
}

bool GestorEfectos::estaActivo(TipoPowerUp tipo) const
{
    bool encontrado = false;
    efectosActivos.paraCada([&](const EfectoTemporal *efecto) {
        if (efecto->tipo == tipo)
            encontrado = true;
    });
    return encontrado;
}

void GestorEfectos::activar(TipoPowerUp tipo, double duracionSegundos)
{
    if (estaActivo(tipo)) {
        // Ya estaba: solo se renueva su duración.
        efectosActivos.paraCada([&](EfectoTemporal *efecto) {
            if (efecto->tipo == tipo)
                efecto->segundosRestantes = duracionSegundos;
        });
        return;
    }
    efectosActivos.apilar(new EfectoTemporal{tipo, duracionSegundos});
}

/**
 * Para quitar efectos del medio de una pila se usan dos pilas:
 *  1) Se vacía la pila original; los efectos que siguen vigentes pasan a una pila auxiliar.
 *  2) Se devuelven de la auxiliar a la original, lo que restaura el orden inicial.
 */
bool GestorEfectos::actualizar(double dt)
{
    Pila<EfectoTemporal *> vigentes;
    bool algunoTermino = false;

    while (!efectosActivos.estaVacia()) {
        EfectoTemporal *efecto = efectosActivos.desapilar();
        efecto->segundosRestantes -= dt;
        if (efecto->segundosRestantes <= 0) {
            delete efecto;
            algunoTermino = true;
        } else {
            vigentes.apilar(efecto);
        }
    }
    while (!vigentes.estaVacia())
        efectosActivos.apilar(vigentes.desapilar());

    return algunoTermino;
}

void GestorEfectos::deshacerTodos()
{
    while (!efectosActivos.estaVacia())
        delete efectosActivos.desapilar();
}

double GestorEfectos::factorAncho() const
{
    double factor = 1.0;
    if (estaActivo(TipoPowerUp::AlargarPaleta))
        factor *= Const::FACTOR_ALARGAR;
    if (estaActivo(TipoPowerUp::ReducirPaleta))
        factor *= Const::FACTOR_REDUCIR;
    return factor;
}

double GestorEfectos::factorVelocidad() const
{
    return estaActivo(TipoPowerUp::Velocidad) ? Const::FACTOR_VELOCIDAD : 1.0;
}

bool GestorEfectos::laserActivo() const
{
    return estaActivo(TipoPowerUp::Laser);
}

int GestorEfectos::multiplicadorPuntos() const
{
    return estaActivo(TipoPowerUp::Multiplicador) ? Const::MULTIPLICADOR_PUNTOS : 1;
}

/** Texto para el HUD, del efecto más reciente al más antiguo. Ejemplo: "LASER 8s   x2 5s". */
QString GestorEfectos::resumenParaHud() const
{
    QString resumen;
    efectosActivos.paraCada([&](const EfectoTemporal *efecto) {
        QString nombre;
        switch (efecto->tipo) {
        case TipoPowerUp::AlargarPaleta: nombre = "PALETA+"; break;
        case TipoPowerUp::ReducirPaleta: nombre = "PALETA-"; break;
        case TipoPowerUp::Laser:         nombre = "LÁSER"; break;
        case TipoPowerUp::Multiplicador: nombre = "x2"; break;
        case TipoPowerUp::Velocidad:     nombre = "VELOC"; break;
        default: return;
        }
        if (!resumen.isEmpty())
            resumen += "   ";
        resumen += QString("%1 %2s").arg(nombre).arg(static_cast<int>(std::ceil(efecto->segundosRestantes)));
    });
    return resumen;
}
