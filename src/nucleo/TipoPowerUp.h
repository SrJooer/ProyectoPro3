#ifndef TIPOPOWERUP_H
#define TIPOPOWERUP_H

/** Los siete power-ups del juego. El valor numérico también se usa como bit en las máscaras de nivel. */
enum class TipoPowerUp {
    AlargarPaleta = 0,
    ReducirPaleta,
    PelotaExtra,
    Laser,
    Multiplicador,
    VidaExtra,
    Velocidad,
    Cantidad          // no es un power-up: solo cuenta cuántos hay
};

/** Convierte un tipo en su bit para armar máscaras como: bit(Laser) | bit(VidaExtra). */
constexpr unsigned bit(TipoPowerUp tipo)
{
    return 1u << static_cast<unsigned>(tipo);
}

#endif
