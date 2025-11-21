//
// Created by er3ck on 17-11-2025.
//

#ifndef UNTITLED8_ARBOLENHEBRADO_H
#define UNTITLED8_ARBOLENHEBRADO_H

#include "NodoEnhebrado.h"

/**
 * @class ArbolEnhebrado
 * @brief Arbol Binario Enhebrado para gestion de asientos ocupados del concierto
 *
 * Implementa un árbol binario enhebrado que permite recorrido in-orden eficiente sin recursion ni pila auxiliar.
 *
 * Las hebras son punteros que reemplazan los nullptr de los hijos, apuntando al predecesor o sucesor in-orden. Esto optimiza el recorrido para mostrar los asientos ocupados en orden ascendente.
 *
 * Ventajas:
 * - Recorrido O(n) sin recursion
 * - Ahorro de espacio
 * - Acceso rapido al sucesor/predecesor in-orden
 */
class ArbolEnhebrado {
private:
    NodoEnhebrado* raiz;  // Puntero a la raiz del arbol

public:
    /**
     * @brief Constructor del arbol enhebrado
     * Inicializa el arbol vacio con raiz en nullptr
     */
    ArbolEnhebrado();

    /**
     * @brief Encuentra el nodo mas a la derecha del subarbol
     * @param nodo Raiz del subarbol a explorar
     * @return Puntero al nodo mas a la derecha (mayor valor)
     *
     * Navega hacia la derecha mientras encuentre hijos reales (no hebras). Util para encontrar el predecesor in-orden.
     */
    NodoEnhebrado* masDerecha(NodoEnhebrado* nodo);

    /**
     * @brief Encuentra el nodo mas a la izquierda del subarbol
     * @param nodo Raiz del subarbol a explorar
     * @return Puntero al nodo más a la izquierda (menor valor)
     *
     * Navega hacia la izquierda mientras encuentre hijos reales (no hebras). Util para iniciar el recorrido in-orden y encontrar sucesores.
     */
    NodoEnhebrado* masIzquierda(NodoEnhebrado* nodo);

    /**
     * @brief Inserta un asistente en el árbol enhebrado
     * @param cliente Puntero al asistente validado que ingreso al concierto
     *
     * Inserta manteniendo el orden por idAsiento y actualiza las hebras
     * automaticamente. El nuevo nodo se enlaza con su predecesor y sucesor
     * in-orden mediante las hebras.
     *
     * Solo se insertan asistentes con entrada valida que pasaron la validacion.
     */
    void insertar(Asistente* cliente);

    /**
     * @brief Recorre el arbol en orden ascendente sin recursion
     *
     * Utiliza las hebras para navegar eficientemente entre nodos,
     * mostrando todos los asistentes ingresados ordenados por numero de asiento.
     */
    void inOrden();

    /**
     * @brief Cuenta el total de nodos en el arbol
     * @return Cantidad de asistentes registrados en el arbol
     *
     * Metodo publico que inicia el conteo recursivo desde la raiz
     */
    int contarNodos();

    /**
     * @brief Cuenta recursivamente los nodos del arbol
     * @param nodo Nodo actual en la recursion
     * @return Cantidad de nodos en el subarbol
     *
     * Metodo auxiliar recursivo que solo cuenta hijos reales (no hebras).
     * Distingue entre punteros que apuntan a hijos y punteros que son hebras.
     */
    int contarNodosRec(NodoEnhebrado* nodo);

    /**
     * @brief Destructor del arbol enhebrado
     */
    ~ArbolEnhebrado() = default;
};

#endif //UNTITLED8_ARBOLENHEBRADO_H
