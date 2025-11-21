//
// Created by er3ck on 14-11-2025.
//

#ifndef UNTITLED8_NODOCOLA_H
#define UNTITLED8_NODOCOLA_H

#include "../Cliente/Asistente.h"

/**
 * @class NodoCola
 * @brief Nodo individual de la estructura Cola
 *
 * Representa un elemento en la cola de asistentes.
 * Cada nodo contiene:
 * - Un puntero al asistente (dato)
 * - Un puntero al siguiente nodo en la cola (enlace)
 *
 * Estructura basica para implementar cola FIFO mediante lista enlazada.
 * El enlace simple permite agregar al final y quitar del frente.
 */
class NodoCola {
private:
    Asistente* cliente;      // Puntero al asistente almacenado en este nodo
    NodoCola* siguiente;     // Puntero al siguiente nodo en la cola (nullptr si es el ultimo)

public:
    /**
     * @brief Constructor del nodo de cola
     * @param cliente Puntero al asistente a almacenar
     *
     * Inicializa el nodo con el asistente proporcionado
     * y el puntero siguiente en nullptr (nodo sin enlazar inicialmente)
     */
    NodoCola(Asistente* cliente);

    /**
     * @brief Obtiene el asistente almacenado en el nodo
     * @return Puntero al asistente
     *
     * Permite acceder al dato del nodo sin modificarlo
     */
    Asistente* getCliente();

    /**
     * @brief Obtiene el siguiente nodo en la cola
     * @return Puntero al siguiente nodo, nullptr si es el último
     *
     * Permite recorrer la cola de frente a final
     */
    NodoCola* getSiguiete();

    /**
     * @brief Establece el siguiente nodo en la cola
     * @param nuevo Puntero al nodo que será el siguiente
     *
     * Usado durante la operación de encolar para enlazar nodos
     */
    void setSiguiente(NodoCola* nuevo);
};

#endif //UNTITLED8
