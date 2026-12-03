#ifndef TIPOPOWERUP_H
#define TIPOPOWERUP_H

/**
 * Los power-ups del juego. El valor numérico también se usa como bit en las máscaras de nivel.
 * Los cuatro últimos (bomba, escudo, congelar y fuego) solo aparecen en el modo libre.
 */
enum class TipoPowerUp {
    AlargarPaleta = 0,
    ReducirPaleta,
    PelotaExtra,
    Laser,
    Multiplicador,
    VidaExtra,
    Velocidad,
    Bomba,            // el próximo bloque que toque la pelota explota (3x3, también metálicos)
    Escudo,           // piso temporal que devuelve la pelota
    Congelar,         // detiene la bajada de los bloques (modo libre)
    Fuego,            // la pelota atraviesa los bloques rompiéndolos
    Cantidad          // no es un power-up: solo cuenta cuántos hay
};

/** Convierte un tipo en su bit para armar máscaras como: bit(Laser) | bit(VidaExtra). */
constexpr unsigned bit(TipoPowerUp tipo)
{
    return 1u << static_cast<unsigned>(tipo);
}

/** Máscara con todos los power-ups (la usa el modo libre). */
constexpr unsigned TODOS_LOS_POWERUPS = (1u << static_cast<unsigned>(TipoPowerUp::Cantidad)) - 1u;

#endif
