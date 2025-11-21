//
// Created by er3ck on 17-11-2025.
//

#include "ArbolEnhebrado.h"
#include <iostream>

/**
 * Constructor que inicializa el árbol enhebrado vacío
 */
ArbolEnhebrado::ArbolEnhebrado() {
    this->raiz = nullptr;
}

/**
 * Encuentra el nodo con el mayor valor (mas a la derecha) en el subarbol
 * Solo sigue punteros derechos que sean hijos reales, no hebras
 * Retorna el último nodo real encontrado hacia la derecha
 */
NodoEnhebrado * ArbolEnhebrado::masDerecha(NodoEnhebrado *nodo) {
    if (nodo == nullptr) {
        return nullptr;
    }

    // Avanzar a la derecha mientras sea hijo real (no hebra)
    while (!nodo->getEsHebraDer()) {
        nodo = nodo->getDerecho();
    }

    return nodo;
}

/**
 * Encuentra el nodo con el menor valor (más a la izquierda) en el subarbol
 * Solo sigue punteros izquierdos que sean hijos reales, no hebras
 * Crucial para iniciar el recorrido in-orden desde el nodo mínimo
 */
NodoEnhebrado * ArbolEnhebrado::masIzquierda(NodoEnhebrado *nodo) {
    if (nodo == nullptr) {
        return nullptr;
    }

    // Avanzar a la izquierda mientras sea hijo real (no hebra)
    while (!nodo->getEsHebraIzq()) {
        nodo = nodo->getIzquierdo();
    }

    return nodo;
}

/**
 * Inserta un nuevo asistente en el árbol enhebrado manteniendo:
 * 1. Orden por idAsiento
 * 2. Hebras correctamente enlazadas al predecesor/sucesor in-orden
 *
 * Proceso:
 * 1. Buscar posicion de insercion
 * 2. Crear nuevo nodo
 * 3. Actualizar hebras del nuevo nodo para que apunten a su predecesor/sucesor
 * 4. Actualizar el padre para que apunte al nuevo nodo (ya no es hebra)
 */
void ArbolEnhebrado::insertar(Asistente *cliente) {
    NodoEnhebrado* nuevo = new NodoEnhebrado(cliente);

    // Caso especial: arbol vacio
    if (raiz == nullptr) {
        raiz = nuevo;
        return;
    }

    // Buscar posición de insercion
    NodoEnhebrado* actual = raiz;
    NodoEnhebrado* padre = nullptr;

    while (actual != nullptr) {
        padre = actual;

        if (cliente->getIdAsiento() < actual->getCliente()->getIdAsiento()) {
            // Ir a la izquierda
            if (!actual->getEsHebraIzq()) {
                // Es hijo real, seguir bajando
                actual = actual->getIzquierdo();
            } else {
                // Es hebra, posicion encontrada
                break;
            }
        } else {
            // Ir a la derecha
            if (!actual->getEsHebraDer()) {
                // Es hijo real, seguir bajando
                actual = actual->getDerecho();
            } else {
                // Es hebra, posicion encontrada
                break;
            }
        }
    }

    // Insertar y actualizar hebras según la posicion
    if (cliente->getIdAsiento() < padre->getCliente()->getIdAsiento()) {
        // Insertar como hijo izquierdo
        nuevo->izquierdo = padre->izquierdo;  // Heredar hebra izquierda del padre
        nuevo->derecho = padre;                // Hebra derecha apunta al padre (sucesor)
        padre->esHebraIzq = false;            // El padre ahora tiene hijo real izquierdo
        padre->izquierdo = nuevo;             // Establecer enlace del padre al hijo
    } else {
        // Insertar como hijo derecho
        nuevo->derecho = padre->derecho;      // Heredar hebra derecha del padre
        nuevo->izquierdo = padre;             // Hebra izquierda apunta al padre (predecesor)
        padre->esHebraDer = false;           // El padre ahora tiene hijo real derecho
        padre->derecho = nuevo;              // Establecer enlace del padre al hijo
    }
}

/**
 * Recorrido in-orden iterativo usando hebras (sin recursion)
 * Muestra todos los asistentes ingresados en orden ascendente por asiento
 *
 * Algoritmo:
 * 1. Empezar desde el nodo más a la izquierda (menor)
 * 2. Procesar nodo actual
 * 3. Si derecho es hebra: seguir la hebra (es el sucesor directo)
 * 4. Si derecho es hijo: ir al nodo más a la izquierda de ese subárbol
 * 5. Repetir hasta recorrer todos los nodos
 */
void ArbolEnhebrado::inOrden() {
    if (raiz == nullptr) {
        std::cout << "Arbol vacio" << std::endl;
        return;
    }

    // Comenzar desde el nodo con menor valor
    NodoEnhebrado* actual = masIzquierda(raiz);

    // Recorrer usando hebras
    while (actual != nullptr) {
        // Procesar nodo actual: mostrar informacion del asistente
        std::cout << "ID: " << actual->getCliente()->getId()
             << " - " << actual->getCliente()->getNombre()
             << " - Asiento: " << actual->getCliente()->getIdAsiento()
             << " - VIP: " << (actual->getCliente()->getVip()) << std::endl;

        // Avanzar al siguiente nodo in-orden
        if (actual->esHebraDer) {
            // Si derecho es hebra, seguirla (apunta al sucesor in-orden)
            actual = actual->derecho;
        } else {
            // Si derecho es hijo real, ir al nodo mas a la izquierda de ese subarbol
            actual = masIzquierda(actual->derecho);
        }
    }
}

/**
 * Metodo publico que inicia el conteo de nodos desde la raíz
 * Retorna el total de asistentes registrados en el árbol
 */
int ArbolEnhebrado::contarNodos() {
    return contarNodosRec(raiz);
}

/**
 * Cuenta recursivamente los nodos distinguiendo entre hijos reales y hebras
 * Solo cuenta y desciende por punteros que sean hijos reales, ignora hebras
 *
 * Esto es crucial porque las hebras son referencias circulares que causarian conteo infinito si no se distinguieran
 */
int ArbolEnhebrado::contarNodosRec(NodoEnhebrado *nodo) {
    if (nodo == nullptr) {
        return 0;
    }

    // Contar nodo actual
    int cuenta = 1;

    // Contar subarbol izquierdo solo si es hijo real (no hebra)
    if (!nodo->esHebraIzq) {
        cuenta += contarNodosRec(nodo->izquierdo);
    }

    // Contar subarbol derecho solo si es hijo real (no hebra)
    if (!nodo->esHebraDer) {
        cuenta += contarNodosRec(nodo->derecho);
    }

    return cuenta;
}
