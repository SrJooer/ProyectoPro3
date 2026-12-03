#include "Pelota.h"
#include "Constantes.h"

#include <algorithm>
#include <cmath>

std::atomic<int> Pelota::contador{0};

Pelota::Pelota(int id, double x, double y, double rapidezInicial)
    : identificador(id)
    , posX(x)
    , posY(y)
    , radioPelota(Const::PELOTA_RADIO)
    , rapidez(rapidezInicial)
{
    ++contador;
}

Pelota::~Pelota()
{
    --contador;
}

void Pelota::lanzar(double anguloRad)
{
    // El eje Y de Qt crece hacia abajo, por eso "arriba" es -cos.
    velX = rapidez * std::sin(anguloRad);
    velY = -rapidez * std::cos(anguloRad);
}

void Pelota::mover(double dt)
{
    posX += velX * dt;
    posY += velY * dt;
}

void Pelota::girar(double anguloRad)
{
    const double coseno = std::cos(anguloRad);
    const double seno = std::sin(anguloRad);
    const double nuevaVx = velX * coseno - velY * seno;
    const double nuevaVy = velX * seno + velY * coseno;
    velX = nuevaVx;
    velY = nuevaVy;
    evitarTrayectoriaHorizontal();
}

void Pelota::fijarRapidez(double nuevaRapidez)
{
    rapidez = nuevaRapidez;
    normalizar();
}

/** Refleja el vector contra una superficie de normal (nx, ny): v' = v - 2(v·n)n. */
void Pelota::reflejar(double normalX, double normalY)
{
    const double productoPunto = velX * normalX + velY * normalY;
    // Solo si la pelota se acerca a la superficie (v·n < 0). Evita reflejar dos veces.
    if (productoPunto < 0) {
        velX -= 2.0 * productoPunto * normalX;
        velY -= 2.0 * productoPunto * normalY;
    }
}

/** Devuelve |v| al valor "rapidez" para que los redondeos no aceleren ni frenen la pelota. */
void Pelota::normalizar()
{
    const double modulo = std::hypot(velX, velY);
    if (modulo > 1e-9) {
        velX *= rapidez / modulo;
        velY *= rapidez / modulo;
    }
}

/** Si la pelota va casi horizontal tardaría mucho en subir o bajar: se fuerza un |vy| mínimo. */
void Pelota::evitarTrayectoriaHorizontal()
{
    const double minimoVy = 0.30 * rapidez;
    if (std::fabs(velY) < minimoVy) {
        const double signoY = (velY < 0 || velY == 0) ? -1.0 : 1.0;
        const double signoX = (velX < 0) ? -1.0 : 1.0;
        velY = signoY * minimoVy;
        velX = signoX * std::sqrt(rapidez * rapidez - velY * velY);
    }
}

bool Pelota::rebotarParedes(const QRectF &area)
{
    bool rebote = false;

    if (posX - radioPelota < area.left()) {
        posX = area.left() + radioPelota;
        reflejar(1, 0);
        rebote = true;
    } else if (posX + radioPelota > area.right()) {
        posX = area.right() - radioPelota;
        reflejar(-1, 0);
        rebote = true;
    }

    if (posY - radioPelota < area.top()) {
        posY = area.top() + radioPelota;
        reflejar(0, 1);
        rebote = true;
    }

    // Por debajo del área de juego la pelota se pierde.
    if (posY - radioPelota > area.bottom())
        viva = false;

    if (rebote) {
        normalizar();
        evitarTrayectoriaHorizontal();
    }
    return rebote;
}

/**
 * Rebote en la paleta con ángulo variable (requisito del proyecto):
 *   rel = (x_impacto - centro) / (ancho / 2)      -> de -1 (borde izq.) a +1 (borde der.)
 *   ángulo = rel * 60°
 * En el centro sale casi vertical; en los extremos sale con más ángulo horizontal.
 */
bool Pelota::rebotarPaleta(const QRectF &paleta)
{
    if (velY <= 0)
        return false; // solo rebota cuando va bajando

    // Punto de la paleta más cercano al centro de la pelota.
    const double cercanoX = std::clamp(posX, paleta.left(), paleta.right());
    const double cercanoY = std::clamp(posY, paleta.top(), paleta.bottom());
    const double dx = posX - cercanoX;
    const double dy = posY - cercanoY;
    if (dx * dx + dy * dy > radioPelota * radioPelota)
        return false;

    if (posY <= paleta.center().y()) {
        double relativo = (posX - paleta.center().x()) / (paleta.width() / 2.0);
        relativo = std::clamp(relativo, -1.0, 1.0);
        const double angulo = relativo * Const::ANGULO_MAX;
        velX = rapidez * std::sin(angulo);
        velY = -rapidez * std::cos(angulo);
        posY = paleta.top() - radioPelota - 0.01;
    } else {
        // Golpe en el costado de la paleta: rebote horizontal normal.
        const double normalX = (posX < paleta.center().x()) ? -1.0 : 1.0;
        posX = (normalX < 0) ? paleta.left() - radioPelota : paleta.right() + radioPelota;
        reflejar(normalX, 0);
        normalizar();
    }
    return true;
}

/**
 * Piso temporal (power-up Escudo): si la pelota baja y su borde inferior cruza la línea,
 * se refleja con la normal (0, -1), igual que en el techo pero al revés.
 */
bool Pelota::rebotarEscudo(double yEscudo)
{
    if (velY <= 0 || posY + radioPelota < yEscudo)
        return false;
    posY = yEscudo - radioPelota;
    reflejar(0, -1);
    normalizar();
    evitarTrayectoriaHorizontal();
    return true;
}

/** Contacto círculo-rectángulo sin modificar la pelota (la pelota de fuego atraviesa lo que toca). */
bool Pelota::tocaRect(const QRectF &rect) const
{
    const double dx = posX - std::clamp(posX, rect.left(), rect.right());
    const double dy = posY - std::clamp(posY, rect.top(), rect.bottom());
    return dx * dx + dy * dy <= radioPelota * radioPelota;
}

/**
 * Colisión círculo-rectángulo:
 *  1) Se busca el punto del rectángulo más cercano al centro de la pelota.
 *  2) Si la distancia a ese punto es menor que el radio, hay choque.
 *  3) La normal es la dirección de ese punto hacia el centro (sirve también en las esquinas).
 *  4) Se saca la pelota del rectángulo y se refleja el vector.
 * Devuelve true solo si la pelota iba contra la superficie (un choque "real").
 */
bool Pelota::colisionarRect(const QRectF &rect)
{
    const double cercanoX = std::clamp(posX, rect.left(), rect.right());
    const double cercanoY = std::clamp(posY, rect.top(), rect.bottom());
    const double dx = posX - cercanoX;
    const double dy = posY - cercanoY;
    const double distanciaCuadrada = dx * dx + dy * dy;
    if (distanciaCuadrada > radioPelota * radioPelota)
        return false;

    double normalX;
    double normalY;
    if (distanciaCuadrada > 1e-9) {
        const double distancia = std::sqrt(distanciaCuadrada);
        normalX = dx / distancia;
        normalY = dy / distancia;
        posX = cercanoX + normalX * (radioPelota + 0.01);
        posY = cercanoY + normalY * (radioPelota + 0.01);
    } else {
        // El centro quedó dentro del rectángulo: se sale por la cara más cercana.
        const double izquierda = posX - rect.left();
        const double derecha = rect.right() - posX;
        const double arriba = posY - rect.top();
        const double abajo = rect.bottom() - posY;
        const double minimo = std::min(std::min(izquierda, derecha), std::min(arriba, abajo));
        if (minimo == izquierda) {
            normalX = -1; normalY = 0; posX = rect.left() - radioPelota;
        } else if (minimo == derecha) {
            normalX = 1; normalY = 0; posX = rect.right() + radioPelota;
        } else if (minimo == arriba) {
            normalX = 0; normalY = -1; posY = rect.top() - radioPelota;
        } else {
            normalX = 0; normalY = 1; posY = rect.bottom() + radioPelota;
        }
    }

    const bool ibaContra = (velX * normalX + velY * normalY) < 0;
    reflejar(normalX, normalY);
    normalizar();
    evitarTrayectoriaHorizontal();
    return ibaContra;
}
