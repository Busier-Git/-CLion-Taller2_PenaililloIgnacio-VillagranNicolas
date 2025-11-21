//
// Created by er3ck on 17-11-2025.
//

#include "NodoEnhebrado.h"

/**
 * Constructor que inicializa un nodo enhebrado nuevo
 *
 * Estado inicial:
 * - Cliente asignado
 * - Punteros en nullptr (se configuran durante inserción en el árbol)
 * - Ambas banderas en true (indica que ambos punteros son hebras inicialmente)
 *
 * Las hebras se actualizaran durante la insercion para apuntar al predecesor in-orden (izquierdo) y sucesor in-orden (derecho)
 */
NodoEnhebrado::NodoEnhebrado(Asistente *cliente) {
    this->cliente = cliente; // Asistente que ocupa este asiento
    this->izquierdo = nullptr; // Inicialmente sin conexion izquierda
    this->derecho = nullptr; // Inicialmente sin conexion derecha
    this->esHebraIzq = true; // Marca izquierdo como hebra (no hijo)
    this->esHebraDer = true; // Marca derecho como hebra (no hijo)
}

/**
 * Retorna el asistente asociado a este nodo
 * Usado para acceder a informacion del asistente durante recorridos
 * (Id, nombre, número de asiento, categoría VIP)
 */
Asistente * NodoEnhebrado::getCliente() {
    return this->cliente;
}

/**
 * Retorna el puntero izquierdo del nodo
 * Puede ser:
 * - Hijo izquierdo real (si esHebraIzq == false)
 * - Hebra al predecesor in-orden (si esHebraIzq == true)
 *
 * Verificar esHebraIzq antes de descender recursivamente
 */
NodoEnhebrado * NodoEnhebrado::getIzquierdo() {
    return this->izquierdo;
}

/**
 * Retorna el puntero derecho del nodo
 * Puede ser:
 * - Hijo derecho real (si esHebraDer == false)
 * - Hebra al sucesor in-orden (si esHebraDer == true)
 *
 * Verificar esHebraDer antes de descender recursivamente o usar la hebra para navegar al siguiente nodo in-orden
 */
NodoEnhebrado * NodoEnhebrado::getDerecho() {
    return this->derecho;
}

/**
 * Indica si el puntero izquierdo es una hebra o un hijo real
 *
 * Retorno:
 * - true: izquierdo apunta al predecesor in-orden (hebra)
 * - false: izquierdo apunta a un hijo real del subarbol izquierdo
 *
 * Usado en recorridos para saber si se debe seguir descendiendo
 * o si se alcanzó un extremo del subarbol
 */
bool NodoEnhebrado::getEsHebraIzq() {
    return this->esHebraIzq;
}

/**
 * Indica si el puntero derecho es una hebra o un hijo real
 *
 * Retorno:
 * - true: derecho apunta al sucesor in-orden (hebra)
 * - false: derecho apunta a un hijo real del subarbol derecho
 *
 * Si es true, simplemente seguir la hebra al siguiente nodo.
 * Si es false, descender al nodo mas a la izquierda del subarbol derecho.
 */
bool NodoEnhebrado::getEsHebraDer() {
    return this->esHebraDer;
}
