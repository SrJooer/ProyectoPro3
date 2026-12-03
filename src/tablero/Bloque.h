#ifndef BLOQUE_H
#define BLOQUE_H

class Sprite;

enum class TipoBloque {
    Vacio,           // celda sin bloque
    Simple,          // se destruye con 1 golpe
    Reforzado,       // necesita 2 o 3 golpes y cambia de color con el daño
    Indestructible   // metálico: solo rebota la pelota
};

/**
 * Una celda de la matriz. Es un objeto pequeño: la MatrizBloques guarda
 * un arreglo de Bloque por fila (Bloque** matriz).
 *
 * Quién puede tocar cada campo (importante por el hilo de física):
 *   - tipo y golpesRestantes: SOLO el hilo de física mientras la partida corre
 *                             (el hilo principal solo los toca con el motor en pausa y
 *                             sincronizado: al construir, al guardar y al bajar filas).
 *   - tipoOriginal y premio : se fijan al construir el nivel y luego son de solo lectura.
 *   - item                  : SOLO el hilo principal (es un objeto gráfico).
 * Como cada hilo toca campos distintos, no hace falta un mutex.
 */
class Bloque
{
public:
    void configurar(TipoBloque nuevoTipo, int golpes, int premioPowerUp);
    bool esDestruible() const { return tipo == TipoBloque::Simple || tipo == TipoBloque::Reforzado; }

    TipoBloque tipo = TipoBloque::Vacio;
    int golpesRestantes = 0;

    TipoBloque tipoOriginal = TipoBloque::Vacio;
    int premio = -1;                // -1 = sin premio; si no, el valor de un TipoPowerUp

    Sprite *item = nullptr;
};

#endif
