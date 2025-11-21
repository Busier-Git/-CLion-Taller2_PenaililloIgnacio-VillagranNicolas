//
// Created by er3ck on 14-11-2025.
//

#include "NodoCola.h"

/**
 * Constructor que inicializa un nodo de cola
 *
 * El nodo se crea sin enlace (siguiente = nullptr), que sera establecido posteriormente cuando se agregue a la cola
 */
NodoCola::NodoCola(Asistente *cliente) {
    this->cliente = cliente;     // Almacenar referencia al asistente
    this->siguiente = nullptr;   // Inicialmente sin enlace al siguiente nodo
}

/**
 * Retorna el asistente almacenado en este nodo
 *
 * Usado al desencolar para extraer el dato antes de liberar el nodo, y para consultar información del asistente sin removerlo de la cola
 */
Asistente * NodoCola::getCliente() {
    return this->cliente;
}

/**
 * Retorna el puntero al siguiente nodo en la cola
 *
 * Usado para:
 * - Avanzar el frente durante desencolado
 * - Recorrer la cola (si fuera necesario)
 *
 * Retorna nullptr si este es el ultimo nodo de la cola
 */
NodoCola * NodoCola::getSiguiete() {
    return this->siguiente;
}

/**
 * Establece el enlace al siguiente nodo en la cola
 *
 * 1. El nodo actual (final) se enlaza al nuevo nodo
 * 2. El nuevo nodo se convierte en el nuevo final
 *
 * Esto mantiene la cadena de enlaces de la lista enlazada
 */
void NodoCola::setSiguiente(NodoCola* nuevo) {
    this->siguiente = nuevo;
}
