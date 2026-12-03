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

/**
 * Reserva la matriz con punteros dobles: primero el arreglo de punteros (una entrada por fila)
 * y luego las columnas de cada fila. La cantidad de filas se decide aquí, en tiempo de ejecución.
 */
void MatrizBloques::reservarMemoria(int cantidadFilas)
{
    filas = std::clamp(cantidadFilas, 1, Const::FILAS_MAX);
    matriz = new Bloque *[filas];
    for (int fila = 0; fila < filas; ++fila)
        matriz[fila] = new Bloque[Const::COLUMNAS];

    for (int fila = 0; fila < Const::FILAS_MAX; ++fila) {
        desplazamiento[fila] = 0;
        velocidadFila[fila] = 0;
        limiteIzquierdo[fila] = 0;
        limiteDerecho[fila] = 0;
        desplazamientoVisible[fila] = 0;
    }
}

/** Libera primero los objetos gráficos, después cada fila con delete[] y al final el arreglo de punteros. */
void MatrizBloques::liberarTodo()
{
    if (!matriz)
        return;

    for (int fila = 0; fila < filas; ++fila) {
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
int MatrizBloques::elegirPremio(unsigned powerUpsPermitidos, double probabilidad) const
{
    if (powerUpsPermitidos == 0 || QRandomGenerator::global()->generateDouble() >= probabilidad)
        return -1;

    int candidatos[static_cast<int>(TipoPowerUp::Cantidad)];
    int cantidad = 0;
    for (int tipo = 0; tipo < static_cast<int>(TipoPowerUp::Cantidad); ++tipo) {
        if (powerUpsPermitidos & (1u << tipo))
            candidatos[cantidad++] = tipo;
    }
    return candidatos[QRandomGenerator::global()->bounded(cantidad)];
}

/**
 * El gráfico se crea en coordenadas locales (0,0) y se coloca con setPos: así, cuando la fila
 * baja (modo libre) o se desplaza (nivel 3), basta con mover el objeto.
 */
void MatrizBloques::crearItemGrafico(int fila, int columna, int tono)
{
    Bloque &bloque = matriz[fila][columna];
    if (tono < 0)
        tono = fila;
    bloque.item = new Sprite(QRectF(0, 0, Const::BLOQUE_ANCHO, Const::BLOQUE_ALTO), Sprite::Forma::Redondeado,
                             colorDe(bloque.tipoOriginal, bloque.golpesRestantes, tono));
    colocarItem(fila, columna);
    if (bloque.tipoOriginal == TipoBloque::Indestructible)
        bloque.item->setBorde(Tema::BLOQUE_INDESTRUCTIBLE_BORDE, 2);
    else
        bloque.item->setBorde(Tema::BLOQUE_CONTORNO, 2);   // contorno verde oscuro, estilo caricatura
    bloque.item->setImagen(imagenDe(bloque.tipoOriginal, bloque.golpesRestantes, tono));
    escena->addItem(bloque.item);
    ++items;
}

/**
 * Calcula, para cada fila, cuánto puede desplazarse a izquierda y derecha sin
 * salirse de la pantalla (según sus bloques de más a la izquierda y a la derecha).
 */
void MatrizBloques::prepararFilas(const Niveles::ConfiguracionNivel &nivel)
{
    for (int fila = 0; fila < filas; ++fila) {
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
        if (nivel.filasMoviles && hayEspacio && fila < Const::FILAS)
            velocidadFila[fila] = nivel.velocidadFila[fila];
    }
}

void MatrizBloques::construir(const Niveles::ConfiguracionNivel &nivel, int variante)
{
    liberarTodo();
    reservarMemoria(Const::FILAS);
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
            const int premio = (tipo == TipoBloque::Indestructible)
                                   ? -1 : elegirPremio(powerUpsActivos, Const::PROBABILIDAD_POWERUP);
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
    reservarMemoria(Const::FILAS);
    powerUpsActivos = nivel.powerUpsPermitidos;

    for (int fila = 0; fila < Const::FILAS; ++fila) {
        for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
            const int tipoGuardado = tipos[fila][columna];
            if (tipoGuardado <= static_cast<int>(TipoBloque::Vacio)
                || tipoGuardado > static_cast<int>(TipoBloque::Indestructible))
                continue;

            const TipoBloque tipo = static_cast<TipoBloque>(tipoGuardado);
            Bloque &bloque = matriz[fila][columna];
            const int premio = (tipo == TipoBloque::Indestructible)
                                   ? -1 : elegirPremio(powerUpsActivos, Const::PROBABILIDAD_POWERUP);
            bloque.configurar(tipo, std::clamp(golpes[fila][columna], 0, 3), premio);
            crearItemGrafico(fila, columna);
            if (bloque.esDestruible())
                ++destruiblesRestantes;
        }
    }
    prepararFilas(nivel);
}

// =============================================================================
// Modo libre: la matriz que baja
// =============================================================================

void MatrizBloques::construirVacia(int cantidadFilas, unsigned powerUpsPermitidos)
{
    liberarTodo();
    reservarMemoria(cantidadFilas);
    powerUpsActivos = powerUpsPermitidos;
    filasGeneradas = 0;
}

/**
 * Baja toda la matriz una fila SIN copiar bloques: solo se rotan los punteros de las filas.
 *
 *   antes:  matriz[0] -> A   matriz[1] -> B   ...   matriz[16] -> Q (fila de peligro)
 *   después: matriz[0] -> Q'  matriz[1] -> A   ...   matriz[16] -> P
 *
 * La última fila se recicla como fila nueva de arriba (Q'): se vacía, se rellena con los
 * códigos recibidos y vuelve a usarse, así que no se pide ni se libera memoria con new/delete.
 */
bool MatrizBloques::bajarUnaFila(const int codigos[Const::COLUMNAS], double probabilidadPremio)
{
    if (!matriz)
        return false;

    // 1) La última fila sale por abajo: se liberan sus gráficos y sus bloques quedan vacíos.
    //    (Un bloque destruible nunca llega aquí, porque al tocar esa fila la partida ya terminó;
    //     los metálicos sí, y simplemente desaparecen.)
    const int ultima = filas - 1;
    for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
        Bloque &bloque = matriz[ultima][columna];
        if (bloque.esDestruible())
            --destruiblesRestantes;
        liberarBloqueGrafico(ultima, columna);
        bloque = Bloque();
    }

    // 2) Rotación de punteros: cada fila baja un lugar y la reciclada pasa a ser la fila 0.
    Bloque *reciclada = matriz[ultima];
    for (int fila = ultima; fila > 0; --fila) {
        matriz[fila] = matriz[fila - 1];
        desplazamiento[fila] = desplazamiento[fila - 1];
        velocidadFila[fila] = velocidadFila[fila - 1];
        limiteIzquierdo[fila] = limiteIzquierdo[fila - 1];
        limiteDerecho[fila] = limiteDerecho[fila - 1];
        desplazamientoVisible[fila] = desplazamientoVisible[fila - 1];
    }
    matriz[0] = reciclada;
    desplazamiento[0] = velocidadFila[0] = limiteIzquierdo[0] = limiteDerecho[0] = 0;
    desplazamientoVisible[0] = 0;

    // 3) Se llena la fila nueva y se crean sus gráficos (cada fila nueva con otro tono de verde).
    const int tono = filasGeneradas++ % 5;
    for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
        TipoBloque tipo;
        int golpes;
        decodificar(codigos[columna], tipo, golpes);
        if (tipo == TipoBloque::Vacio)
            continue;
        Bloque &bloque = matriz[0][columna];
        const int premio = (tipo == TipoBloque::Indestructible) ? -1 : elegirPremio(powerUpsActivos, probabilidadPremio);
        bloque.configurar(tipo, golpes, premio);
        crearItemGrafico(0, columna, tono);
        if (bloque.esDestruible())
            ++destruiblesRestantes;
    }

    // 4) Los gráficos de las demás filas se mueven a su nueva posición.
    for (int fila = 1; fila < filas; ++fila) {
        for (int columna = 0; columna < Const::COLUMNAS; ++columna)
            colocarItem(fila, columna);
    }

    // 5) ¿Algún bloque destruible llegó a la línea de peligro?
    for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
        if (matriz[ultima][columna].esDestruible())
            return true;
    }
    return false;
}

/** Copia el estado lógico a dos matrices simples. Solo se llama con el motor de física en pausa. */
void MatrizBloques::exportarEstado(int tipos[Const::FILAS][Const::COLUMNAS],
                                   int golpes[Const::FILAS][Const::COLUMNAS]) const
{
    for (int fila = 0; fila < Const::FILAS; ++fila) {
        for (int columna = 0; columna < Const::COLUMNAS; ++columna) {
            const bool existe = matriz && fila < filas;
            tipos[fila][columna] = existe ? static_cast<int>(matriz[fila][columna].tipo) : 0;
            golpes[fila][columna] = existe ? matriz[fila][columna].golpesRestantes : 0;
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
    if (!matriz || fila < 0 || fila >= filas)
        return;
    desplazamientoVisible[fila] = desplazamientoFila;
    for (int columna = 0; columna < Const::COLUMNAS; ++columna)
        colocarItem(fila, columna);
}

/** Pone el gráfico de una celda en su lugar: la posición de su fila más el corrimiento lateral. */
void MatrizBloques::colocarItem(int fila, int columna)
{
    Sprite *item = matriz[fila][columna].item;
    if (item)
        item->setPos(rectBase(fila, columna).topLeft() + QPointF(desplazamientoVisible[fila], 0));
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
 * Rompe un bloque de una vez sin importar los golpes que le queden (pelota de fuego y bomba).
 * Un metálico solo se rompe aquí: no cuenta en destruiblesRestantes y no suelta premio.
 */
ResultadoChoque MatrizBloques::destruirBloque(int fila, int columna)
{
    Bloque &bloque = matriz[fila][columna];
    if (bloque.tipo == TipoBloque::Vacio)
        return {};

    const QRectF rect = rectCelda(fila, columna);
    ResultadoChoque resultado;
    resultado.tipo = ResultadoChoque::Tipo::Destruido;
    resultado.fila = fila;
    resultado.columna = columna;
    resultado.centroX = rect.center().x();
    resultado.centroY = rect.center().y();

    if (bloque.esDestruible()) {
        --destruiblesRestantes;
        resultado.premio = bloque.premio;
    }
    bloque.tipo = TipoBloque::Vacio;
    bloque.golpesRestantes = 0;
    return resultado;
}

/** Bomba: recorre el cuadrado de 3x3 alrededor de la celda y rompe todo lo que encuentre. */
int MatrizBloques::explotar(int filaCentro, int columnaCentro, ResultadoChoque destruidos[9])
{
    if (!matriz)
        return 0;
    int cantidad = 0;
    for (int fila = std::max(0, filaCentro - 1); fila <= std::min(filas - 1, filaCentro + 1); ++fila) {
        for (int columna = std::max(0, columnaCentro - 1);
             columna <= std::min(Const::COLUMNAS - 1, columnaCentro + 1); ++columna) {
            const ResultadoChoque resultado = destruirBloque(fila, columna);
            if (resultado.tipo == ResultadoChoque::Tipo::Destruido)
                destruidos[cantidad++] = resultado;
        }
    }
    return cantidad;
}

/**
 * Choque pelota-matriz. En lugar de revisar los 80 bloques, con aritmética de
 * índices se calculan solo las celdas que toca la pelota (a lo sumo unas 4).
 * Si toca varias, se atiende la más cercana al centro de la pelota.
 */
ResultadoChoque MatrizBloques::chocarPelota(Pelota &pelota, bool atravesar)
{
    if (!matriz)
        return {};

    int primeraFila = static_cast<int>(std::floor((pelota.y() - pelota.radio() - Const::GRILLA_Y) / PASO_Y));
    int ultimaFila = static_cast<int>(std::floor((pelota.y() + pelota.radio() - Const::GRILLA_Y) / PASO_Y));
    primeraFila = std::max(primeraFila, 0);
    ultimaFila = std::min(ultimaFila, filas - 1);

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

    // Pelota de fuego: el bloque destruible que toca se rompe entero y la pelota sigue de largo.
    if (atravesar && matriz[filaElegida][columnaElegida].esDestruible()) {
        if (!pelota.tocaRect(rectCelda(filaElegida, columnaElegida)))
            return {};
        return destruirBloque(filaElegida, columnaElegida);
    }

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
    for (int fila = filas - 1; fila >= 0; --fila) {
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
    for (int fila = 0; fila < filas; ++fila) {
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
