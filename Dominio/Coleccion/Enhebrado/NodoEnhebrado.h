//
// Created by er3ck on 17-11-2025.
//

#ifndef UNTITLED8_NODOENHEBRADO_H
#define UNTITLED8_NODOENHEBRADO_H

#include "../../Cliente/Asistente.h"

/**
 * @class NodoEnhebrado
 * @brief Nodo del Arbol Binario Enhebrado
 */
class NodoEnhebrado {
private:
    Asistente* cliente;  // Puntero al asistente que ocupa este asiento (privado para encapsulacion)

public:
    // Atributos publicos para acceso directo durante inserción
    NodoEnhebrado* izquierdo; // Puntero izquierdo: hijo real o hebra al predecesor
    NodoEnhebrado* derecho;  // Puntero derecho: hijo real o hebra al sucesor
    bool esHebraIzq; // true si izquierdo es hebra, false si es hijo real
    bool esHebraDer; // true si derecho es hebra, false si es hijo real

    /**
     * @brief Constructor del nodo enhebrado
     * @param cliente Puntero al asistente que ingreso al concierto
     *
     * Inicializa el nodo con:
     * - Punteros en nullptr (se actualizan durante inserción)
     * - Ambas banderas en true (inicialmente ambos son hebras, no hijos)
     */
    NodoEnhebrado(Asistente* cliente);

    /**
     * @brief Obtiene el asistente asociado a este nodo
     * @return Puntero al objeto Asistente
     *
     * Permite acceder a toda la informacion del asistente
     * (ID, nombre, asiento, categoría VIP)
     */
    Asistente* getCliente();

    /**
     * @brief Obtiene el puntero izquierdo del nodo
     * @return Puntero al nodo izquierdo o hebra al predecesor
     *
     * Verificar esHebraIzq para saber si es hijo real o hebra
     */
    NodoEnhebrado* getIzquierdo();

    /**
     * @brief Obtiene el puntero derecho del nodo
     * @return Puntero al nodo derecho o hebra al sucesor
     *
     * Verificar esHebraDer para saber si es hijo real o hebra
     */
    NodoEnhebrado* getDerecho();

    /**
     * @brief Indica si el puntero izquierdo es una hebra
     * @return true si izquierdo es hebra (predecesor in-orden),
     * false si izquierdo es hijo real
     */
    bool getEsHebraIzq();

    /**
     * @brief Indica si el puntero derecho es una hebra
     * @return true si derecho es hebra (sucesor in-orden),
     * false si derecho es hijo real
     */
    bool getEsHebraDer();
};

#endif //UNTITLED8_NODOENHEBRADO_H
