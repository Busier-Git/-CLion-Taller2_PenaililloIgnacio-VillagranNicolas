//
// Created by er3ck on 14-11-2025.
//

#include "Cola.h"

/**
 * Constructor que inicializa una cola vacia
 * Estado inicial: sin elementos, frente y final apuntan a nullptr
 */
Cola::Cola() {
    this->frente = nullptr;  // No hay primer elemento
    this->final = nullptr;   // No hay último elemento
    tamano = 0;              // Cola vacía
}

/**
 * Agrega un nuevo asistente al final de la cola
 *
 * Casos:
 * 1. Cola vacia: el nuevo nodo es tanto frente como final
 * 2. Cola con elementos: se enlaza al final y se actualiza el puntero final
 *
 * Mantiene el principio FIFO: los que llegan primero salen primero
 */
void Cola::agregarAFila(Asistente *cliente) {
    NodoCola* nuevo = new NodoCola(cliente);

    if (estaVacia()) {
        // Caso especial: primer elemento de la cola
        frente = nuevo;
        final = nuevo;
    } else {
        // Caso general: agregar al final
        final->setSiguiente(nuevo);  // Enlazar el último nodo actual con el nuevo
        final = nuevo;                // Actualizar el puntero final
    }

    tamano++;  // Incrementar contador de elementos
}

/**
 * Quita el asistente del frente de la cola
 *
 * Proceso:
 * 1. Guardar referencia al cliente del frente
 * 2. Avanzar el puntero frente al siguiente nodo
 * 3. Si la cola queda vacia, actualizar tambien final a nullptr
 * 4. Liberar memoria del nodo removido
 * 5. Retornar el cliente
 */
Asistente * Cola::quitarDeFila() {
    if (estaVacia()) {
        // Cola vacia: no hay nada que quitar
        return nullptr;
    }

    // Guardar referencia al nodo a eliminar
    NodoCola* aux = frente;

    // Extraer el cliente antes de liberar el nodo
    Asistente* cliente = aux->getCliente();

    // Avanzar el frente al siguiente elemento
    frente = frente->getSiguiete();

    // Si el frente quedo en nullptr, la cola está vacia
    if (frente == nullptr) {
        final = nullptr;  // Actualizar final tambien
    }

    // Liberar memoria del nodo
    delete aux;

    // Decrementar contador
    tamano--;

    return cliente;
}

/**
 * Verifica si la cola está vacia
 * Una cola está vacia cuando el frente apunta a nullptr
 */
bool Cola::estaVacia() {
    return frente == nullptr;
}

/**
 * Retorna el numero de elementos actualmente en la cola
 * Util para estadísticas y validaciones
 */
int Cola::getTamano() {
    return this->tamano;
}

/**
 * Retorna el nodo del frente sin removerlo
 * Permite consultar quien es el siguiente sin procesarlo
 */
NodoCola * Cola::getFrente() {
    return this->frente;
}

/**
 * Retorna el nodo del final sin removerlo
 * Permite consultar quien fue el último en llegar
 */
NodoCola * Cola::getFinal() {
    return this->final;
}

Cola::~Cola() {
    while (!estaVacia()) {
        NodoCola* aux = frente;
        frente = frente->getSiguiete();
        delete aux;
    }
    final = nullptr;
}
