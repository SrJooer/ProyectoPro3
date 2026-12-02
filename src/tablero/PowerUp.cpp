#include "PowerUp.h"
#include "Constantes.h"
#include "Tema.h"

#include <QBrush>
#include <QFont>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QPen>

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

/** Dibuja una cápsula de color con una etiqueta corta. Se llama después de construir el objeto concreto. */
void PowerUp::crearGrafico(QGraphicsScene *escenaJuego)
{
    escena = escenaJuego;
    capsula = new QGraphicsRectItem(-Const::POWERUP_ANCHO / 2, -Const::POWERUP_ALTO / 2,
                                    Const::POWERUP_ANCHO, Const::POWERUP_ALTO);
    capsula->setBrush(QBrush(color()));
    capsula->setPen(QPen(Qt::white, 1));
    capsula->setZValue(8);
    capsula->setPos(centroX, centroY);

    texto = new QGraphicsSimpleTextItem(etiqueta(), capsula);
    texto->setFont(QFont("Consolas", 9, QFont::Bold));
    texto->setBrush(QBrush(Tema::FONDO));
    texto->setPos(-texto->boundingRect().width() / 2, -texto->boundingRect().height() / 2);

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
    QColor color() const override { return Tema::ROJO_CLARO; }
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
    QColor color() const override { return QColor("#8ECAE6"); }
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
    QColor color() const override { return QColor("#FFB703"); }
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
    QColor color() const override { return QColor("#F4A261"); }
    bool esBeneficioso() const override { return false; }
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
    case TipoPowerUp::Cantidad:      return nullptr;
    }
    nuevo->crearGrafico(escena);
    return nuevo;
}
