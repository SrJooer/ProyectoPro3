#ifndef PILA_H
#define PILA_H

/**
 * Pila (LIFO: el último en entrar es el primero en salir) hecha a mano con
 * nodos enlazados y punteros.
 *
 *   cima -> [C] -> [B] -> [A]
 *   apilar(D) deja D en la cima; desapilar() saca C.
 *
 * Uso en el juego: pila de efectos temporales de los power-ups. El efecto más
 * reciente queda en la cima y, al perder una vida o cambiar de nivel, los
 * efectos se deshacen en orden inverso al que se activaron.
 *
 * Igual que Cola: libera sus nodos, pero no los objetos si guarda punteros.
 */
template <typename T>
class Pila
{
public:
    Pila() = default;
    ~Pila() { vaciar(); }

    Pila(const Pila &) = delete;
    Pila &operator=(const Pila &) = delete;

    /** Coloca un elemento en la cima. O(1). */
    void apilar(const T &valor)
    {
        Nodo *nuevo = new Nodo(valor);
        nuevo->siguiente = tope;
        tope = nuevo;
        ++cantidad;
    }

    /** Saca y devuelve el elemento de la cima. Precondición: !estaVacia(). O(1). */
    T desapilar()
    {
        Nodo *nodoSalida = tope;
        T valor = nodoSalida->dato;
        tope = tope->siguiente;
        delete nodoSalida;
        --cantidad;
        return valor;
    }

    /** Consulta la cima sin sacarla. Precondición: !estaVacia(). */
    const T &cima() const { return tope->dato; }

    bool estaVacia() const { return tope == nullptr; }
    int tamano() const { return cantidad; }

    /** Libera todos los nodos (no los objetos apuntados). */
    void vaciar()
    {
        while (tope) {
            Nodo *siguiente = tope->siguiente;
            delete tope;
            tope = siguiente;
        }
        cantidad = 0;
    }

    /** Recorre de la cima hacia el fondo sin modificar la pila: accion(const T&). */
    template <typename Funcion>
    void paraCada(Funcion accion) const
    {
        for (const Nodo *actual = tope; actual; actual = actual->siguiente)
            accion(actual->dato);
    }

private:
    struct Nodo
    {
        explicit Nodo(const T &valor) : dato(valor) {}
        T dato;
        Nodo *siguiente = nullptr;
    };

    Nodo *tope = nullptr;
    int cantidad = 0;
};

#endif
