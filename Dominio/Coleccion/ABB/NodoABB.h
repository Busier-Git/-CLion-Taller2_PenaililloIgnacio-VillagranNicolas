//
// Created by er3ck on 17-11-2025.
//

#ifndef UNTITLED8_NODOABB_H
#define UNTITLED8_NODOABB_H

#include "../../Cliente/Asistente.h"

/**
 * @brief Constantes de estado para las entradas
 *
 * HABILITADO = 0: Entrada valida que aun no ha sido usada
 * USADO = 1: Entrada que ya fue validada y el asistente ingreso
 * RECHAZADO = 2: Entrada invalida o rechazada por el sistema
 *
 * Estos estados permiten mantener historial sin eliminar nodos del ABB
 */

/**
 * @class NodoABB
 * @brief Nodo del Arbol Binario de Busqueda para validacion de entradas
 *
 * Cada nodo representa una entrada valida del concierto, indexada por numero de asiento. Mantiene un estado que cambia durante el proceso de validacion sin eliminar el nodo del arbol.
 *
 * La estructura permite búsqueda O(log n) en promedio y conserva el historial de todas las entradas procesadas.
 */
class NodoABB {
private:
    int idAsiento;          // numero de asiento unico
    Asistente* cliente;     // Puntero al asistente propietario de la entrada
    int estado;             // Estado actual: 0=HABILITADO, 1=USADO, 2=RECHAZADO
    NodoABB* izquierdo;    // Puntero al hijo izquierdo (asientos menores)
    NodoABB* derecho;      // Puntero al hijo derecho (asientos mayores)

public:
    /**
     * @brief Constructor del nodo ABB
     * @param idAsiento Numero de asiento
     * @param cliente Puntero al asistente asociado a esta entrada
     *
     * Inicializa el nodo con estado HABILITADO (0) y sin hijos
     */
    NodoABB(int idAsiento, Asistente* cliente);

    /**
     * @brief Obtiene el número de asiento (clave del nodo)
     * @return ID del asiento
     */
    int getIdAsiento();

    /**
     * @brief Obtiene el asistente asociado a esta entrada
     * @return Puntero al objeto Asistente
     */
    Asistente* getCliente();

    /**
     * @brief Obtiene el estado actual de la entrada
     * @return Estado: 0=HABILITADO, 1=USADO, 2=RECHAZADO
     */
    int getEstado();

    /**
     * @brief Obtiene referencia al puntero del hijo izquierdo
     * @return Referencia al puntero izquierdo (permite modificación)
     *
     * Retorna referencia para permitir modificación directa en insercion recursiva
     */
    NodoABB *&getIzquierdo();

    /**
     * @brief Obtiene referencia al puntero del hijo derecho
     * @return Referencia al puntero derecho (permite modificación)
     *
     * Retorna referencia para permitir modificación directa en inserción recursiva
     */
    NodoABB *&getDerecho();

    /**
     * @brief Cambia el estado de la entrada
     * @param nuevo Nuevo estado (0=HABILITADO, 1=USADO, 2=RECHAZADO)
     *
     * Metodo critico para marcar entradas como usadas sin eliminar el nodo.
     * Previene que la misma entrada se use múltiples veces.
     */
    void setEstado(int nuevo);
};

#endif //UNTITLED8_NODOABB_H
