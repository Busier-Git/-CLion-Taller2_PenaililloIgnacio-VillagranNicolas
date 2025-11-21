//
// Created by er3ck on 17-11-2025.
//

#ifndef UNTITLED8_ABB_H
#define UNTITLED8_ABB_H

#include "NodoABB.h"

/**
 * @class ABB
 * @brief Arbol Binario de Busqueda para la validacion de entradas del concierto
 *
 * Implementa un ABB que almacena las entradas válidas del concierto, indexadas por numero de asiento. Permite validar entradas sin eliminar nodos, solo marcando su estado (HABILITADO -> USADO) para conservar el historial.
 *
 * Estructura clave para detectar entradas duplicadas e intentos de colarse.
 */
class ABB {
private:
    NodoABB* raiz;  // Puntero a la raiz del arbol

public:
    /**
     * @brief Constructor del ABB
     * Inicializa el arbol vacio con raiz en nullptr
     */
    ABB();

    /**
     * @brief Inserta recursivamente un nodo en el ABB
     * @param nodo Referencia al puntero del nodo actual
     * @param idAsiento número de asiento
     * @param cliente Puntero al asistente asociado a esta entrada
     *
     * Metodo auxiliar recursivo:
     * menores a la izquierda, mayores a la derecha
     */
    void insertarRec(NodoABB*& nodo, int idAsiento, Asistente* cliente);

    /**
     * @brief Busca recursivamente un nodo por ID de asiento
     * @param nodo Puntero al nodo actual en la recursión
     * @param idAsiento numero de asiento
     * @return Puntero al nodo encontrado, nullptr si no existe
     *
     * Metodo auxiliar recursivo para busqueda en el ABB
     */
    NodoABB* buscarRec(NodoABB* nodo, int idAsiento);

    /**
     * @brief Recorre el arbol en orden (izquierda-raiz-derecha) recursivamente
     * @param nodo Puntero al nodo actual en la recursión
     *
     * Metodo auxiliar recursivo que imprime los asientos en orden ascendente
     * junto con su estado actual (HABILITADO, USADO, RECHAZADO)
     */
    void inOrdenRec(NodoABB* nodo);

    /**
     * @brief Inserta una entrada valida en el ABB
     * @param idAsiento Numero de asiento
     * @param cliente Puntero al asistente propietario de esta entrada
     *
     * Metodo publico que inicia la insercion recursiva desde la raiz
     */
    void insertar(int idAsiento, Asistente* cliente);

    /**
     * @brief Busca una entrada por número de asiento
     * @param idAsiento Numero de asiento a buscar
     * @return Puntero al nodo encontrado, nullptr si no existe
     *
     * Metodo publico que inicia la busqueda recursiva desde la raiz
     */
    NodoABB* buscar(int idAsiento);

    /**
     * @brief Marca una entrada como usada sin eliminar el nodo
     * @param idAsiento Numero de asiento a marcar como usado
     *
     * Cambia el estado del nodo de HABILITADO (0) a USADO (1),
     * manteniendo el nodo en el árbol para conservar el historial.
     * Esto previene que la misma entrada se use dos veces.
     */
    void marcarUsado(int idAsiento);

    /**
     * @brief Muestra todas las entradas del ABB en orden ascendente
     *
     * Metodo público que inicia el recorrido in-orden desde la raiz,
     * mostrando cada asiento con su estado actual
     */
    void mostrarInOrden();

    /**
     * @brief Destructor del ABB
     */
    ~ABB() = default;
};

#endif //UNTITLED8_ABB_H
