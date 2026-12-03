#include "Niveles.h"
#include "TipoPowerUp.h"

namespace Niveles {

namespace {

// Códigos para dibujar los diseños como una matriz legible.
constexpr int V = 0;   // vacío
constexpr int S = 1;   // bloque simple (1 golpe)
constexpr int D = 2;   // reforzado de 2 golpes
constexpr int T = 3;   // reforzado de 3 golpes
constexpr int X = 9;   // indestructible (metálico)

const ConfiguracionNivel NIVELES[TOTAL] = {
    // ------------------------------------------------------------------ Nivel 1
    {
        "Muro estándar",
        "Bloques de un solo golpe, velocidad constante y power-ups básicos.",
        200, 380, 0, 380,
        bit(TipoPowerUp::AlargarPaleta) | bit(TipoPowerUp::PelotaExtra) | bit(TipoPowerUp::VidaExtra),
        false,
        {0, 0, 0, 0, 0, 0, 0, 0},
        2,
        {
            {   // Variante A: muro completo
                {S, S, S, S, S, S, S, S, S, S},
                {S, S, S, S, S, S, S, S, S, S},
                {S, S, S, S, S, S, S, S, S, S},
                {S, S, S, S, S, S, S, S, S, S},
                {S, S, S, S, S, S, S, S, S, S},
                {S, S, S, S, S, S, S, S, S, S},
                {V, V, V, V, V, V, V, V, V, V},
                {V, V, V, V, V, V, V, V, V, V},
            },
            {   // Variante B: embudo
                {S, S, S, S, S, S, S, S, S, S},
                {S, S, S, S, S, S, S, S, S, S},
                {V, S, S, S, S, S, S, S, S, V},
                {V, V, S, S, S, S, S, S, V, V},
                {V, V, V, S, S, S, S, V, V, V},
                {V, V, V, V, S, S, V, V, V, V},
                {V, V, V, V, V, V, V, V, V, V},
                {V, V, V, V, V, V, V, V, V, V},
            },
        },
    },
    // ------------------------------------------------------------------ Nivel 2
    {
        "Muro blindado",
        "Bloques reforzados, obstáculos metálicos y power-ups.",
        270, 420, 0, 420,
        bit(TipoPowerUp::AlargarPaleta) | bit(TipoPowerUp::Velocidad) | bit(TipoPowerUp::VidaExtra)
            | bit(TipoPowerUp::PelotaExtra) | bit(TipoPowerUp::Laser),
        false,
        {0, 0, 0, 0, 0, 0, 0, 0},
        2,
        {
            {   // Variante A: blindaje con topes metalicos
                {T, T, T, T, T, T, T, T, T, T},
                {S, S, S, S, S, S, S, S, S, S},
                {D, D, X, S, S, S, S, X, D, D},
                {S, S, X, S, D, D, S, X, S, S},
                {S, S, S, S, S, S, S, S, S, S},
                {V, D, V, D, V, D, V, D, V, D},
                {V, V, V, V, V, V, V, V, V, V},
                {X, V, V, V, V, V, V, V, V, X},
            },
            {   // Variante B: fortaleza con una compuerta central
                {T, S, S, S, S, S, S, S, S, T},
                {S, D, S, S, S, S, S, S, D, S},
                {S, S, D, S, S, S, S, D, S, S},
                {X, X, X, X, V, V, X, X, X, X},
                {S, S, S, S, S, S, S, S, S, S},
                {D, D, D, D, D, D, D, D, D, D},
                {V, V, V, V, V, V, V, V, V, V},
                {V, V, V, V, V, V, V, V, V, V},
            },
        },
    },
    // ------------------------------------------------------------------ Nivel 3
    {
        "Muros en movimiento",
        "Filas que se desplazan, multipelota y velocidad creciente.",
        270, 430, 4, 620,
        bit(TipoPowerUp::AlargarPaleta) | bit(TipoPowerUp::ReducirPaleta) | bit(TipoPowerUp::PelotaExtra)
            | bit(TipoPowerUp::Laser) | bit(TipoPowerUp::Multiplicador) | bit(TipoPowerUp::VidaExtra)
            | bit(TipoPowerUp::Velocidad),
        true,
        {60, -55, 45, -65, 70, -50, 0, 0},
        2,
        {
            {   // Variante A
                {V, V, S, S, S, S, S, S, V, V},
                {V, D, D, D, D, D, D, V, V, V},
                {S, S, X, S, S, S, V, V, V, V},
                {V, V, V, T, T, T, T, T, T, V},
                {V, S, S, S, S, S, S, V, V, V},
                {V, V, X, S, D, D, S, X, V, V},
                {V, V, V, V, V, V, V, V, V, V},
                {V, V, V, V, V, V, V, V, V, V},
            },
            {   // Variante B
                {V, S, S, S, S, S, S, V, V, V},
                {V, V, D, D, T, T, D, D, V, V},
                {S, S, S, X, S, S, V, V, V, V},
                {V, V, V, V, S, X, S, T, S, S},
                {V, D, D, X, D, D, V, V, V, V},
                {V, V, S, S, S, S, S, S, S, V},
                {V, V, V, V, V, V, V, V, V, V},
                {V, V, V, V, V, V, V, V, V, V},
            },
        },
    },
};

} // namespace

const ConfiguracionNivel &configuracion(int numeroNivel)
{
    if (numeroNivel < 1 || numeroNivel > TOTAL)
        numeroNivel = 1;
    return NIVELES[numeroNivel - 1];
}

} // namespace Niveles
