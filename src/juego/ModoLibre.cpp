#include "ModoLibre.h"

#include <QRandomGenerator>

#include <algorithm>

void ModoLibre::reiniciar()
{
    *this = ModoLibre();
}

// Reloj: bajada, caos temporal y lluvia de premios

EventosModoLibre ModoLibre::avanzar(double dt, bool bajadaCongelada)
{
    EventosModoLibre eventos;

    if (!bajadaCongelada) {
        tiempoDesdeBajada += dt;
        if (tiempoDesdeBajada >= intervaloBajada()) {
            tiempoDesdeBajada = 0;
            eventos.bajarFila = true;
        }
    }

    // Caos temporal (el del medidor): cuenta hacia atrás hasta terminar.
    if (!caosPermanente && caosRestante > 0) {
        caosRestante -= dt;
        if (caosRestante <= 0) {
            caosRestante = 0;
            eventos.terminaCaos = true;
        }
    }

    // Lluvia de power-ups: solo mientras dura el caos.
    if (enCaos()) {
        tiempoLluvia += dt;
        if (tiempoLluvia >= Const::INTERVALO_LLUVIA_CAOS) {
            tiempoLluvia = 0;
            eventos.soltarPremio = true;
        }
    } else {
        tiempoLluvia = 0;
    }
    return eventos;
}

ResultadoBajada ModoLibre::contarBajada()
{
    ResultadoBajada resultado;
    ++bajadas;
    const int nuevaOleada = 1 + bajadas / Const::BAJADAS_POR_OLEADA;
    if (nuevaOleada > oleadaActual) {
        oleadaActual = nuevaOleada;
        resultado.subeOleada = true;
        if (oleadaActual >= Const::OLEADA_CAOS_PERMANENTE && !caosPermanente) {
            resultado.empiezaCaos = !enCaos();   // si ya había un caos temporal, solo se vuelve permanente
            caosPermanente = true;
        }
    }
    return resultado;
}

// Combo y medidor de caos

bool ModoLibre::registrarBloqueDestruido()
{
    ++combo;
    if (enCaos())
        return false;               // durante el caos el medidor no se llena

    ++medidorCaos;
    if (medidorCaos < umbralCaos)
        return false;

    medidorCaos = 0;
    umbralCaos += Const::INCREMENTO_UMBRAL_CAOS;   // el siguiente caos cuesta más
    caosRestante = Const::DURACION_CAOS;
    return true;
}

int ModoLibre::multiplicadorCombo() const
{
    return std::min(1 + combo / Const::BLOQUES_POR_COMBO, Const::COMBO_MAXIMO);
}

double ModoLibre::llenadoCaos() const
{
    if (caosPermanente)
        return 1.0;
    if (caosRestante > 0)
        return caosRestante / Const::DURACION_CAOS;
    return static_cast<double>(medidorCaos) / umbralCaos;
}

// Dificultad según la oleada

double ModoLibre::rapidez() const
{
    return std::min(Const::RAPIDEZ_LIBRE_MAXIMA,
                    Const::RAPIDEZ_LIBRE_INICIAL + Const::RAPIDEZ_LIBRE_POR_OLEADA * (oleadaActual - 1));
}

double ModoLibre::intervaloBajada() const
{
    return std::max(Const::INTERVALO_BAJADA_MINIMO,
                    Const::INTERVALO_BAJADA_INICIAL - Const::REDUCCION_BAJADA_POR_OLEADA * (oleadaActual - 1));
}

double ModoLibre::probabilidadPremio() const
{
    return enCaos() ? Const::PROBABILIDAD_POWERUP_CAOS : Const::PROBABILIDAD_POWERUP;
}

double ModoLibre::factorDuracionEfectos() const
{
    return enCaos() ? Const::FACTOR_EFECTOS_CAOS : 1.0;
}

/**
 * Fila nueva. Los tipos aparecen poco a poco:
 *   oleada 1: solo simples · oleada 2+: reforzados de 2 golpes · oleada 3+: de 3 golpes ·
 *   oleada 4+: metálicos (como mucho 2 por fila).
 * Cada tipo gana probabilidad con la oleada hasta un tope, y siempre queda al menos
 * un bloque destruible para que la fila tenga algo que romper.
 */
void ModoLibre::generarFila(int codigos[Const::COLUMNAS]) const
{
    constexpr double PROBABILIDAD_HUECO = 0.15;
    const int o = oleadaActual;
    const double pMetal = (o >= 4) ? std::min(0.03 * (o - 3), 0.10) : 0.0;
    const double pTriple = (o >= 3) ? std::min(0.06 * (o - 2), 0.25) : 0.0;
    const double pDoble = (o >= 2) ? std::min(0.10 * (o - 1), 0.35) : 0.0;

    QRandomGenerator *azar = QRandomGenerator::global();
    int metalicos = 0;
    int destruibles = 0;
    for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
        const double tirada = azar->generateDouble();
        double acumulado = PROBABILIDAD_HUECO;
        int codigo = 1;                                         // simple
        if (tirada < acumulado) {
            codigo = 0;                                         // hueco
        } else if (tirada < (acumulado += pMetal) && metalicos < 2) {
            codigo = 9;
            ++metalicos;
        } else if (tirada < (acumulado += pTriple)) {
            codigo = 3;
        } else if (tirada < (acumulado += pDoble)) {
            codigo = 2;
        }
        codigos[columna] = codigo;
        if (codigo >= 1 && codigo <= 3)
            ++destruibles;
    }
    if (destruibles == 0)
        codigos[azar->bounded(Const::COLUMNAS)] = 1;
}
