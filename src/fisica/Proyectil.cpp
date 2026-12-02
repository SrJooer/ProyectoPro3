#include "Proyectil.h"

std::atomic<int> Proyectil::contador{0};

Proyectil::Proyectil(int id, double x, double y, double velocidadY)
    : identificador(id)
    , posX(x)
    , posY(y)
    , velY(velocidadY)
{
    ++contador;
}

Proyectil::~Proyectil()
{
    --contador;
}
