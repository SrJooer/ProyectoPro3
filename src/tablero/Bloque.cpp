#include "Bloque.h"

void Bloque::configurar(TipoBloque nuevoTipo, int golpes, int premioPowerUp)
{
    tipo = nuevoTipo;
    tipoOriginal = nuevoTipo;
    golpesRestantes = golpes;
    premio = premioPowerUp;
}
