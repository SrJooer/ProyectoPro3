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

bool GestorEfectos::escudoActivo() const
{
    return estaActivo(TipoPowerUp::Escudo);
}

bool GestorEfectos::congelado() const
{
    return estaActivo(TipoPowerUp::Congelar);
}

bool GestorEfectos::fuegoActivo() const
{
    return estaActivo(TipoPowerUp::Fuego);
}

/**
 * Texto para el HUD, del efecto más reciente al más antiguo. Ejemplo: "LÁSER 8s   x2 5s".
 * Como la pila guarda el más reciente en la cima, basta con recorrerla y cortar en "maximo":
 * en el modo caos pueden juntarse muchos efectos y no cabrían todos en la franja.
 */
QString GestorEfectos::resumenParaHud(int maximo) const
{
    QString resumen;
    int mostrados = 0;
    int ocultos = 0;
    efectosActivos.paraCada([&](const EfectoTemporal *efecto) {
        QString nombre;
        switch (efecto->tipo) {
        case TipoPowerUp::AlargarPaleta: nombre = "PALETA+"; break;
        case TipoPowerUp::ReducirPaleta: nombre = "PALETA-"; break;
        case TipoPowerUp::Laser:         nombre = "LÁSER"; break;
        case TipoPowerUp::Multiplicador: nombre = "x2"; break;
        case TipoPowerUp::Velocidad:     nombre = "VELOC"; break;
        case TipoPowerUp::Escudo:        nombre = "ESCUDO"; break;
        case TipoPowerUp::Congelar:      nombre = "HIELO"; break;
        case TipoPowerUp::Fuego:         nombre = "FUEGO"; break;
        default: return;
        }
        if (mostrados >= maximo) {
            ++ocultos;
            return;
        }
        if (!resumen.isEmpty())
            resumen += "   ";
        resumen += QString("%1 %2s").arg(nombre).arg(static_cast<int>(std::ceil(efecto->segundosRestantes)));
        ++mostrados;
    });
    if (ocultos > 0)
        resumen += QString("   +%1").arg(ocultos);
    return resumen;
}
