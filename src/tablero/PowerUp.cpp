#include "PowerUp.h"
#include "Assets.h"
#include "Constantes.h"
#include "Sprite.h"
#include "Tema.h"

#include <QBrush>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>

int PowerUp::contador = 0;

// =============================================================================
// Clase base
// =============================================================================

PowerUp::PowerUp(TipoPowerUp tipo, double x, double y)
    : tipoPowerUp(tipo)
    , centroX(x)
    , centroY(y)
{
    ++contador;
}

PowerUp::~PowerUp()
{
    if (escena && capsula) {
        escena->removeItem(capsula);   // el texto es hijo de la cápsula y se borra con ella
        delete capsula;
    }
    --contador;
}

/**
 * Dibuja el power-up: la imagen de Assets::POWERUP si existe; si no, una cápsula de color
 * con una etiqueta corta. Se llama después de construir el objeto concreto
 * (por eso no se puede hacer en el constructor: color() y etiqueta() son virtuales).
 */
void PowerUp::crearGrafico(QGraphicsScene *escenaJuego)
{
    escena = escenaJuego;
    capsula = new Sprite(QRectF(-Const::POWERUP_ANCHO / 2, -Const::POWERUP_ALTO / 2,
                                Const::POWERUP_ANCHO, Const::POWERUP_ALTO),
                         Sprite::Forma::Redondeado, color());
    capsula->setRadioEsquinas(Const::POWERUP_ALTO / 2);
    capsula->setBorde(Tema::CONTORNO, 2);
    capsula->setZValue(8);
    capsula->setPos(centroX, centroY);

    if (!capsula->setImagen(Assets::POWERUP[static_cast<int>(tipoPowerUp)])) {
        texto = new QGraphicsSimpleTextItem(etiqueta(), capsula);   // hijo de la cápsula: se borra con ella
        texto->setFont(Tema::fuenteJuego(11));
        texto->setBrush(QBrush(Tema::CONTORNO));
        texto->setPos(-texto->boundingRect().width() / 2, -texto->boundingRect().height() / 2);
    }
    escena->addItem(capsula);
}

void PowerUp::caer(double dt)
{
    centroY += Const::POWERUP_VEL_CAIDA * dt;
    if (capsula)
        capsula->setPos(centroX, centroY);
}

QRectF PowerUp::rect() const
{
    return QRectF(centroX - Const::POWERUP_ANCHO / 2, centroY - Const::POWERUP_ALTO / 2,
                  Const::POWERUP_ANCHO, Const::POWERUP_ALTO);
}

bool PowerUp::salioDePantalla() const
{
    return centroY - Const::POWERUP_ALTO / 2 > Const::ALTO;
}

// =============================================================================
// Power-ups concretos (herencia simple de PowerUp)
// =============================================================================

namespace {

/** Paleta más ancha durante unos segundos. */
class PowerUpAlargarPaleta : public PowerUp
{
public:
    PowerUpAlargarPaleta(double x, double y) : PowerUp(TipoPowerUp::AlargarPaleta, x, y) {}
    void aplicar(ReceptorPowerUps &receptor) const override { receptor.activarEfectoTemporal(tipo()); }
    QString etiqueta() const override { return "A+"; }
    QString aviso() const override { return "PALETA LARGA"; }
    QColor color() const override { return Tema::EXITO; }
};

/** Paleta más angosta: es un power-up "malo". */
class PowerUpReducirPaleta : public PowerUp
{
public:
    PowerUpReducirPaleta(double x, double y) : PowerUp(TipoPowerUp::ReducirPaleta, x, y) {}
    void aplicar(ReceptorPowerUps &receptor) const override { receptor.activarEfectoTemporal(tipo()); }
    QString etiqueta() const override { return "A-"; }
    QString aviso() const override { return "PALETA CORTA"; }
    QColor color() const override { return Tema::ROSA_CLARO; }
    bool esBeneficioso() const override { return false; }
};

/** Multipelota: agrega pelotas que salen de la que ya está en juego. */
class PowerUpPelotaExtra : public PowerUp
{
public:
    PowerUpPelotaExtra(double x, double y) : PowerUp(TipoPowerUp::PelotaExtra, x, y) {}
    void aplicar(ReceptorPowerUps &receptor) const override { receptor.agregarPelotasExtra(Const::PELOTAS_POR_POWERUP); }
    QString etiqueta() const override { return "+O"; }
    QString aviso() const override { return "PELOTAS EXTRA"; }
    QColor color() const override { return Tema::POWERUP_PELOTAS; }
};

/** La paleta dispara láser con Espacio o clic durante unos segundos. */
class PowerUpLaser : public PowerUp
{
public:
    PowerUpLaser(double x, double y) : PowerUp(TipoPowerUp::Laser, x, y) {}
    void aplicar(ReceptorPowerUps &receptor) const override { receptor.activarEfectoTemporal(tipo()); }
    QString etiqueta() const override { return "LS"; }
    QString aviso() const override { return "LÁSER: ESPACIO PARA DISPARAR"; }
    QColor color() const override { return Tema::ACENTO; }
};

/** Los puntos valen el doble durante unos segundos. */
class PowerUpMultiplicador : public PowerUp
{
public:
    PowerUpMultiplicador(double x, double y) : PowerUp(TipoPowerUp::Multiplicador, x, y) {}
    void aplicar(ReceptorPowerUps &receptor) const override { receptor.activarEfectoTemporal(tipo()); }
    QString etiqueta() const override { return "x2"; }
    QString aviso() const override { return "PUNTOS x2"; }
    QColor color() const override { return Tema::POWERUP_PUNTOS; }
};

/** Una vida adicional (con un máximo). */
class PowerUpVidaExtra : public PowerUp
{
public:
    PowerUpVidaExtra(double x, double y) : PowerUp(TipoPowerUp::VidaExtra, x, y) {}
    void aplicar(ReceptorPowerUps &receptor) const override { receptor.sumarVida(); }
    QString etiqueta() const override { return "+1"; }
    QString aviso() const override { return "VIDA EXTRA"; }
    QColor color() const override { return Tema::VERDE_AGUA_CLARO; }
};

/** Pelota más rápida por unos segundos: más puntos por segundo, pero más difícil. */
class PowerUpVelocidad : public PowerUp
{
public:
    PowerUpVelocidad(double x, double y) : PowerUp(TipoPowerUp::Velocidad, x, y) {}
    void aplicar(ReceptorPowerUps &receptor) const override { receptor.activarEfectoTemporal(tipo()); }
    QString etiqueta() const override { return ">>"; }
    QString aviso() const override { return "VELOCIDAD EXTRA"; }
    QColor color() const override { return Tema::POWERUP_VELOCIDAD; }
    bool esBeneficioso() const override { return false; }
};

// ---- Power-ups del modo libre ---------------------------------------------

/** El próximo bloque que toque la pelota explota junto con sus 8 vecinos (incluso los metálicos). */
class PowerUpBomba : public PowerUp
{
public:
    PowerUpBomba(double x, double y) : PowerUp(TipoPowerUp::Bomba, x, y) {}
    void aplicar(ReceptorPowerUps &receptor) const override { receptor.armarBomba(); }
    QString etiqueta() const override { return "BOM"; }
    QString aviso() const override { return "BOMBA LISTA"; }
    QColor color() const override { return Tema::POWERUP_BOMBA; }
};

/** Un piso temporal debajo de la paleta: la pelota rebota en él en lugar de perderse. */
class PowerUpEscudo : public PowerUp
{
public:
    PowerUpEscudo(double x, double y) : PowerUp(TipoPowerUp::Escudo, x, y) {}
    void aplicar(ReceptorPowerUps &receptor) const override { receptor.activarEfectoTemporal(tipo()); }
    QString etiqueta() const override { return "ESC"; }
    QString aviso() const override { return "ESCUDO"; }
    QColor color() const override { return Tema::POWERUP_ESCUDO; }
};

/** Detiene la bajada de los bloques durante unos segundos. */
class PowerUpCongelar : public PowerUp
{
public:
    PowerUpCongelar(double x, double y) : PowerUp(TipoPowerUp::Congelar, x, y) {}
    void aplicar(ReceptorPowerUps &receptor) const override { receptor.activarEfectoTemporal(tipo()); }
    QString etiqueta() const override { return "HIE"; }
    QString aviso() const override { return "BLOQUES CONGELADOS"; }
    QColor color() const override { return Tema::POWERUP_HIELO; }
};

/** Pelota de fuego: atraviesa los bloques rompiéndolos de un golpe (en los metálicos sigue rebotando). */
class PowerUpFuego : public PowerUp
{
public:
    PowerUpFuego(double x, double y) : PowerUp(TipoPowerUp::Fuego, x, y) {}
    void aplicar(ReceptorPowerUps &receptor) const override { receptor.activarEfectoTemporal(tipo()); }
    QString etiqueta() const override { return "FUE"; }
    QString aviso() const override { return "PELOTA DE FUEGO"; }
    QColor color() const override { return Tema::POWERUP_FUEGO; }
};

} // namespace

PowerUp *PowerUp::crear(TipoPowerUp tipo, double centroX, double centroY, QGraphicsScene *escena)
{
    PowerUp *nuevo = nullptr;
    switch (tipo) {
    case TipoPowerUp::AlargarPaleta: nuevo = new PowerUpAlargarPaleta(centroX, centroY); break;
    case TipoPowerUp::ReducirPaleta: nuevo = new PowerUpReducirPaleta(centroX, centroY); break;
    case TipoPowerUp::PelotaExtra:   nuevo = new PowerUpPelotaExtra(centroX, centroY);   break;
    case TipoPowerUp::Laser:         nuevo = new PowerUpLaser(centroX, centroY);         break;
    case TipoPowerUp::Multiplicador: nuevo = new PowerUpMultiplicador(centroX, centroY); break;
    case TipoPowerUp::VidaExtra:     nuevo = new PowerUpVidaExtra(centroX, centroY);     break;
    case TipoPowerUp::Velocidad:     nuevo = new PowerUpVelocidad(centroX, centroY);     break;
    case TipoPowerUp::Bomba:         nuevo = new PowerUpBomba(centroX, centroY);         break;
    case TipoPowerUp::Escudo:        nuevo = new PowerUpEscudo(centroX, centroY);        break;
    case TipoPowerUp::Congelar:      nuevo = new PowerUpCongelar(centroX, centroY);      break;
    case TipoPowerUp::Fuego:         nuevo = new PowerUpFuego(centroX, centroY);         break;
    case TipoPowerUp::Cantidad:      return nullptr;
    }
    nuevo->crearGrafico(escena);
    return nuevo;
}
