#ifndef COLA_H
#define COLA_H

/**
 * Cola (FIFO: el primero en entrar es el primero en salir) hecha a mano con
 * nodos enlazados y punteros. No usa ningún contenedor de Qt ni de la STL.
 *
 *   frente -> [A] -> [B] -> [C] <- final
 *   encolar(D) agrega al final; desencolar() saca A.
 *
 * Uso en el juego: pelotas activas, proyectiles láser y power-ups que caen.
 * Para recorrer una cola y quitar elementos intermedios se usa la técnica de
 * "rotación": se desencola cada elemento y se vuelve a encolar si sigue vivo.
 *
 * Importante: la cola libera sus NODOS, pero si guarda punteros (Cola<Pelota*>)
 * el dueño de los objetos es quien debe hacer delete de cada uno.
 */
template <typename T>
class Cola
{
public:
    Cola() = default;
    ~Cola() { vaciar(); }

    Cola(const Cola &) = delete;
    Cola &operator=(const Cola &) = delete;

    /** Agrega un elemento al final. O(1). */
    void encolar(const T &valor)
    {
        Nodo *nuevo = new Nodo(valor);
        if (ultimo)
            ultimo->siguiente = nuevo;
        else
            primero = nuevo;
        ultimo = nuevo;
        ++cantidad;
    }

    /** Saca y devuelve el elemento del frente. Precondición: !estaVacia(). O(1). */
    T desencolar()
    {
        Nodo *nodoSalida = primero;
        T valor = nodoSalida->dato;
        primero = primero->siguiente;
        if (!primero)
            ultimo = nullptr;
        delete nodoSalida;
        --cantidad;
        return valor;
    }

    /** Consulta el elemento del frente sin sacarlo. Precondición: !estaVacia(). */
    const T &frente() const { return primero->dato; }

    bool estaVacia() const { return primero == nullptr; }
    int tamano() const { return cantidad; }

    /** Libera todos los nodos (no los objetos apuntados). */
    void vaciar()
    {
        while (primero) {
            Nodo *siguiente = primero->siguiente;
            delete primero;
            primero = siguiente;
        }
        ultimo = nullptr;
        cantidad = 0;
    }

    /** Recorre de frente a final sin modificar la cola: accion(const T&). */
    template <typename Funcion>
    void paraCada(Funcion accion) const
    {
        for (const Nodo *actual = primero; actual; actual = actual->siguiente)
            accion(actual->dato);
    }

private:
    struct Nodo
    {
        explicit Nodo(const T &valor) : dato(valor) {}
        T dato;
        Nodo *siguiente = nullptr;
    };

    Nodo *primero = nullptr;
    Nodo *ultimo = nullptr;
    int cantidad = 0;
};

#endif
