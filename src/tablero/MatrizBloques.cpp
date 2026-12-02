#include "MatrizBloques.h"
#include "Assets.h"
#include "GestorImagenes.h"
#include "Pelota.h"
#include "Proyectil.h"
#include "Sprite.h"
#include "Tema.h"
#include "TipoPowerUp.h"

#include <QGraphicsScene>
#include <QRandomGenerator>

#include <algorithm>
#include <cmath>
#include <limits>

int MatrizBloques::items = 0;

namespace {

constexpr double PASO_X = Const::BLOQUE_ANCHO + Const::BLOQUE_SEP;
constexpr double PASO_Y = Const::BLOQUE_ALTO + Const::BLOQUE_SEP;
constexpr double MARGEN_PANTALLA = 4;

/** Traduce el código de un diseño (S, D, T, X) a un tipo de bloque y su cantidad de golpes. */
void decodificar(int codigo, TipoBloque &tipo, int &golpes)
{
    switch (codigo) {
    case 1: tipo = TipoBloque::Simple;         golpes = 1; break;
    case 2: tipo = TipoBloque::Reforzado;      golpes = 2; break;
    case 3: tipo = TipoBloque::Reforzado;      golpes = 3; break;
    case 9: tipo = TipoBloque::Indestructible; golpes = 0; break;
    default: tipo = TipoBloque::Vacio;         golpes = 0; break;
    }
}

/** Color por defecto de un bloque: los simples cambian de color por fila; los reforzados, según el daño. */
QColor colorDe(TipoBloque tipoOriginal, int golpesRestantes, int fila)
{
    if (tipoOriginal == TipoBloque::Reforzado) {
        const int indice = std::clamp(golpesRestantes, 1, 3) - 1;
        return Tema::BLOQUE_REFORZADO[indice];
    }
    if (tipoOriginal == TipoBloque::Indestructible)
        return Tema::BLOQUE_INDESTRUCTIBLE;
    return Tema::BLOQUE_SIMPLE_FILAS[fila % 5];
}

/** Imagen opcional de un bloque (Assets.h); nullptr si ese tipo no tiene. Los simples varían de verde por fila. */
const char *imagenDe(TipoBloque tipoOriginal, int golpesRestantes, int fila)
{
    if (tipoOriginal == TipoBloque::Reforzado)
        return Assets::BLOQUE_REFORZADO[std::clamp(golpesRestantes, 1, 3) - 1];
    if (tipoOriginal == TipoBloque::Indestructible)
        return Assets::BLOQUE_INDESTRUCTIBLE;
    const char *deLaFila = Assets::BLOQUE_SIMPLE_FILAS[fila % 5];
    return GestorImagenes::existe(deLaFila) ? deLaFila : Assets::BLOQUE_SIMPLE;
}

} // namespace

// =============================================================================
// Ciclo de vida de la memoria
// =============================================================================

MatrizBloques::MatrizBloques(QGraphicsScene *escenaJuego)
    : escena(escenaJuego)
{
}

MatrizBloques::~MatrizBloques()
{
    liberarTodo();
}

/** Reserva la matriz con punteros dobles: primero las filas, luego las columnas de cada fila. */
void MatrizBloques::reservarMemoria()
{
    matriz = new Bloque *[Const::FILAS];
    for (int fila = 0; fila < Const::FILAS; ++fila)
        matriz[fila] = new Bloque[Const::COLUMNAS];
}

/** Libera primero los objetos gráficos, después cada fila con delete[] y al final el arreglo de punteros. */
void MatrizBloques::liberarTodo()
{
    if (!matriz)
        return;

    for (int fila = 0; fila < Const::FILAS; ++fila) {
        for (int columna = 0; columna < Const::COLUMNAS; ++columna)
            liberarBloqueGrafico(fila, columna);
        delete[] matriz[fila];
        matriz[fila] = nullptr;
    }
    delete[] matriz;
    matriz = nullptr;
    destruiblesRestantes = 0;
}

// =============================================================================
// Construcción del nivel
// =============================================================================

QRectF MatrizBloques::rectBase(int fila, int columna)
{
    return QRectF(Const::GRILLA_X + columna * PASO_X, Const::GRILLA_Y + fila * PASO_Y,
                  Const::BLOQUE_ANCHO, Const::BLOQUE_ALTO);
}

QRectF MatrizBloques::rectCelda(int fila, int columna) const
{
    return rectBase(fila, columna).translated(desplazamiento[fila], 0);
}

/** Elige al azar el power-up que soltará un bloque (o ninguno), solo entre los permitidos del nivel. */
int MatrizBloques::elegirPremio(unsigned powerUpsPermitidos) const
{
    if (powerUpsPermitidos == 0 || QRandomGenerator::global()->generateDouble() >= Const::PROBABILIDAD_POWERUP)
        return -1;

    int candidatos[static_cast<int>(TipoPowerUp::Cantidad)];
    int cantidad = 0;
    for (int tipo = 0; tipo < static_cast<int>(TipoPowerUp::Cantidad); ++tipo) {
        if (powerUpsPermitidos & (1u << tipo))
            candidatos[cantidad++] = tipo;
    }
    return candidatos[QRandomGenerator::global()->bounded(cantidad)];
}

void MatrizBloques::crearItemGrafico(int fila, int columna)
{
    Bloque &bloque = matriz[fila][columna];
    bloque.item = new Sprite(rectBase(fila, columna), Sprite::Forma::Redondeado,
                             colorDe(bloque.tipoOriginal, bloque.golpesRestantes, fila));
    if (bloque.tipoOriginal == TipoBloque::Indestructible)
        bloque.item->setBorde(Tema::BLOQUE_INDESTRUCTIBLE_BORDE, 2);
    else
        bloque.item->setBorde(Tema::BLOQUE_CONTORNO, 2);   // contorno verde oscuro, estilo caricatura
    bloque.item->setImagen(imagenDe(bloque.tipoOriginal, bloque.golpesRestantes, fila));
    escena->addItem(bloque.item);
    ++items;
}

/**
 * Calcula, para cada fila, cuánto puede desplazarse a izquierda y derecha sin
 * salirse de la pantalla (según sus bloques de más a la izquierda y a la derecha).
 */
void MatrizBloques::prepararFilas(const Niveles::ConfiguracionNivel &nivel)
{
    for (int fila = 0; fila < Const::FILAS; ++fila) {
        desplazamiento[fila] = 0;
        velocidadFila[fila] = 0;

        int primera = -1;
        int ultima = -1;
        for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
            if (matriz[fila][columna].tipo == TipoBloque::Vacio)
                continue;
            if (primera < 0)
                primera = columna;
            ultima = columna;
        }
        if (primera < 0)
            continue;

        const QRectF izquierda = rectBase(fila, primera);
        const QRectF derecha = rectBase(fila, ultima);
        limiteIzquierdo[fila] = MARGEN_PANTALLA - izquierda.left();
        limiteDerecho[fila] = (Const::ANCHO - MARGEN_PANTALLA) - derecha.right();

        const bool hayEspacio = (limiteDerecho[fila] - limiteIzquierdo[fila]) > 8.0;
        if (nivel.filasMoviles && hayEspacio)
            velocidadFila[fila] = nivel.velocidadFila[fila];
    }
}

void MatrizBloques::construir(const Niveles::ConfiguracionNivel &nivel, int variante)
{
    liberarTodo();
    reservarMemoria();
    powerUpsActivos = nivel.powerUpsPermitidos;
    variante = std::clamp(variante, 0, nivel.variantes - 1);

    for (int fila = 0; fila < Const::FILAS; ++fila) {
        for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
            TipoBloque tipo;
            int golpes;
            decodificar(nivel.disenos[variante][fila][columna], tipo, golpes);
            if (tipo == TipoBloque::Vacio)
                continue;

            Bloque &bloque = matriz[fila][columna];
            const int premio = (tipo == TipoBloque::Indestructible) ? -1 : elegirPremio(powerUpsActivos);
            bloque.configurar(tipo, golpes, premio);
            crearItemGrafico(fila, columna);
            if (bloque.esDestruible())
                ++destruiblesRestantes;
        }
    }
    prepararFilas(nivel);
}

/** Reconstruye la matriz con el estado de una partida guardada (tipo y golpes de cada celda). */
void MatrizBloques::construirDesdeEstado(const Niveles::ConfiguracionNivel &nivel,
                                         const int tipos[Const::FILAS][Const::COLUMNAS],
                                         const int golpes[Const::FILAS][Const::COLUMNAS])
{
    liberarTodo();
    reservarMemoria();
    powerUpsActivos = nivel.powerUpsPermitidos;

    for (int fila = 0; fila < Const::FILAS; ++fila) {
        for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
            const int tipoGuardado = tipos[fila][columna];
            if (tipoGuardado <= static_cast<int>(TipoBloque::Vacio)
                || tipoGuardado > static_cast<int>(TipoBloque::Indestructible))
                continue;

            const TipoBloque tipo = static_cast<TipoBloque>(tipoGuardado);
            Bloque &bloque = matriz[fila][columna];
            const int premio = (tipo == TipoBloque::Indestructible) ? -1 : elegirPremio(powerUpsActivos);
            bloque.configurar(tipo, std::clamp(golpes[fila][columna], 0, 3), premio);
            crearItemGrafico(fila, columna);
            if (bloque.esDestruible())
                ++destruiblesRestantes;
        }
    }
    prepararFilas(nivel);
}

/** Copia el estado lógico a dos matrices simples. Solo se llama con el motor de física en pausa. */
void MatrizBloques::exportarEstado(int tipos[Const::FILAS][Const::COLUMNAS],
                                   int golpes[Const::FILAS][Const::COLUMNAS]) const
{
    for (int fila = 0; fila < Const::FILAS; ++fila) {
        for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
            tipos[fila][columna] = matriz ? static_cast<int>(matriz[fila][columna].tipo) : 0;
            golpes[fila][columna] = matriz ? matriz[fila][columna].golpesRestantes : 0;
        }
    }
}

// =============================================================================
// Vista (hilo principal)
// =============================================================================

/** Cambia el aspecto de un bloque dañado (tono de color o imagen según los golpes que le quedan). */
void MatrizBloques::actualizarAspecto(int fila, int columna, int golpesRestantes)
{
    Bloque &bloque = matriz[fila][columna];
    if (!bloque.item)
        return;
    bloque.item->setRelleno(colorDe(bloque.tipoOriginal, golpesRestantes, fila));
    bloque.item->setImagen(imagenDe(bloque.tipoOriginal, golpesRestantes, fila));
}

/** Liberación individual: elimina SOLO el objeto gráfico de una celda y deja el resto de la matriz intacta. */
void MatrizBloques::liberarBloqueGrafico(int fila, int columna)
{
    if (!matriz)
        return;
    Bloque &bloque = matriz[fila][columna];
    if (!bloque.item)
        return;
    escena->removeItem(bloque.item);
    delete bloque.item;
    bloque.item = nullptr;
    --items;
}

void MatrizBloques::colocarFila(int fila, double desplazamientoFila)
{
    if (!matriz)
        return;
    for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
        if (matriz[fila][columna].item)
            matriz[fila][columna].item->setPos(desplazamientoFila, 0);
    }
}

TipoBloque MatrizBloques::tipoOriginalDe(int fila, int columna) const
{
    return matriz ? matriz[fila][columna].tipoOriginal : TipoBloque::Vacio;
}

// =============================================================================
// Física (hilo de física)
// =============================================================================

/** Aplica un golpe a un bloque y dice qué ocurrió (rebote metálico, daño o destrucción). */
ResultadoChoque MatrizBloques::aplicarGolpe(int fila, int columna)
{
    Bloque &bloque = matriz[fila][columna];
    const QRectF rect = rectCelda(fila, columna);

    ResultadoChoque resultado;
    resultado.fila = fila;
    resultado.columna = columna;
    resultado.centroX = rect.center().x();
    resultado.centroY = rect.center().y();

    if (!bloque.esDestruible()) {
        resultado.tipo = ResultadoChoque::Tipo::Metal;
        return resultado;
    }

    --bloque.golpesRestantes;
    if (bloque.golpesRestantes > 0) {
        resultado.tipo = ResultadoChoque::Tipo::Danado;
        resultado.golpesRestantes = bloque.golpesRestantes;
        return resultado;
    }

    bloque.tipo = TipoBloque::Vacio;
    --destruiblesRestantes;
    resultado.tipo = ResultadoChoque::Tipo::Destruido;
    resultado.premio = bloque.premio;
    return resultado;
}

/**
 * Choque pelota-matriz. En lugar de revisar los 80 bloques, con aritmética de
 * índices se calculan solo las celdas que toca la pelota (a lo sumo unas 4).
 * Si toca varias, se atiende la más cercana al centro de la pelota.
 */
ResultadoChoque MatrizBloques::chocarPelota(Pelota &pelota)
{
    if (!matriz)
        return {};

    int primeraFila = static_cast<int>(std::floor((pelota.y() - pelota.radio() - Const::GRILLA_Y) / PASO_Y));
    int ultimaFila = static_cast<int>(std::floor((pelota.y() + pelota.radio() - Const::GRILLA_Y) / PASO_Y));
    primeraFila = std::max(primeraFila, 0);
    ultimaFila = std::min(ultimaFila, Const::FILAS - 1);

    int filaElegida = -1;
    int columnaElegida = -1;
    double menorDistancia = std::numeric_limits<double>::max();

    for (int fila = primeraFila; fila <= ultimaFila; ++fila) {
        const double corrimiento = desplazamiento[fila];
        int primeraColumna = static_cast<int>(
            std::floor((pelota.x() - pelota.radio() - Const::GRILLA_X - corrimiento) / PASO_X));
        int ultimaColumna = static_cast<int>(
            std::floor((pelota.x() + pelota.radio() - Const::GRILLA_X - corrimiento) / PASO_X));
        primeraColumna = std::max(primeraColumna, 0);
        ultimaColumna = std::min(ultimaColumna, Const::COLUMNAS - 1);

        for (int columna = primeraColumna; columna <= ultimaColumna; ++columna) {
            if (matriz[fila][columna].tipo == TipoBloque::Vacio)
                continue;
            const QRectF rect = rectCelda(fila, columna);
            const double dx = pelota.x() - std::clamp(pelota.x(), rect.left(), rect.right());
            const double dy = pelota.y() - std::clamp(pelota.y(), rect.top(), rect.bottom());
            const double distancia = dx * dx + dy * dy;
            if (distancia < menorDistancia) {
                menorDistancia = distancia;
                filaElegida = fila;
                columnaElegida = columna;
            }
        }
    }

    if (filaElegida < 0)
        return {};
    if (!pelota.colisionarRect(rectCelda(filaElegida, columnaElegida)))
        return {};
    return aplicarGolpe(filaElegida, columnaElegida);
}

/** Choque proyectil-matriz: se revisa de abajo hacia arriba para golpear primero el bloque más cercano. */
ResultadoChoque MatrizBloques::chocarProyectil(const Proyectil &proyectil)
{
    if (!matriz)
        return {};

    const QRectF zona = proyectil.rect();
    for (int fila = Const::FILAS - 1; fila >= 0; --fila) {
        const QRectF franja = rectCelda(fila, 0);
        if (zona.bottom() < franja.top() || zona.top() > franja.bottom())
            continue;
        for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
            if (matriz[fila][columna].tipo == TipoBloque::Vacio)
                continue;
            if (rectCelda(fila, columna).intersects(zona))
                return aplicarGolpe(fila, columna);
        }
    }
    return {};
}

/** Mueve las filas móviles y las hace rebotar al llegar a los límites de la pantalla. */
void MatrizBloques::avanzarFilas(double dt)
{
    for (int fila = 0; fila < Const::FILAS; ++fila) {
        if (velocidadFila[fila] == 0.0)
            continue;

        desplazamiento[fila] += velocidadFila[fila] * dt;
        if (desplazamiento[fila] > limiteDerecho[fila]) {
            desplazamiento[fila] = limiteDerecho[fila];
            velocidadFila[fila] = -std::fabs(velocidadFila[fila]);
        } else if (desplazamiento[fila] < limiteIzquierdo[fila]) {
            desplazamiento[fila] = limiteIzquierdo[fila];
            velocidadFila[fila] = std::fabs(velocidadFila[fila]);
        }
    }
}
