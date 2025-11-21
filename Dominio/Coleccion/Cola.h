//
// Created by er3ck on 14-11-2025.
//

#ifndef UNTITLED8_COLA_H
#define UNTITLED8_COLA_H

#include "NodoCola.h"

/**
 * @class Cola
 * @brief Cola FIFO para gestión de asistentes
 *
 * Implementa una cola mediante lista enlazada simple con dos punteros:
 * - frente: primer elemento a salir (primero en llegar)
 * - final: ultimo elemento agregado (último en llegar)
 *
 * Usos en el sistema:
 * 1. Cola de ingreso al concierto: todos los asistentes esperan ser validados
 * 2. Cola de merchandising: asistentes interesados en comprar productos
 *
 * Operaciones:
 * - Agregar (agregar al final)
 * - Quitar (quitar del frente)
 *
 * Respeta el orden de llegada: quien llega primero, se atiende primero.
 */
class Cola {
private:
    NodoCola* frente; // Puntero al primer nodo de la cola (siguiente a salir)
    NodoCola* final; // Puntero al último nodo de la cola (ultimo en entrar)
    int tamano; // Cantidad actual de elementos en la cola

public:
    /**
     * @brief Constructor de la cola
     * Inicializa una cola vacía con frente y final en nullptr
     */
    Cola();

    /**
     * @brief Agrega un asistente al final de la cola (encolar)
     * @param cliente Puntero al asistente a agregar
     *
     * El nuevo asistente se coloca al final de la fila, respetando el orden de llegada (FIFO).
     */
    void agregarAFila(Asistente* cliente);

    /**
     * @brief Quita y retorna el asistente del frente de la cola (desencolar)
     * @return Puntero al asistente removido, nullptr si la cola está vacia
     *
     * Remueve el primer asistente de la fila (el que lleva más tiempo esperando) y libera el nodo.
     */
    Asistente* quitarDeFila();

    /**
     * @brief Verifica si la cola está vacia
     * @return true si no hay elementos, false en caso contrario
     */
    bool estaVacia();

    /**
     * @brief Obtiene la cantidad de elementos en la cola
     * @return Numero de asistentes esperando en la cola
     */
    int getTamano();

    /**
     * @brief Obtiene el nodo del frente sin removerlo
     * @return Puntero al nodo del frente (siguiente a ser atendido)
     */
    NodoCola* getFrente();

    /**
     * @brief Obtiene el nodo del final sin removerlo
     * @return Puntero al nodo del final (último en llegar)
     */
    NodoCola* getFinal();

    /**
     * @brief Destructor de la cola
     */
    ~Cola();
};

#endif //UNTITLED8_COLA_H
