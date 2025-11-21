//
// Created by er3ck on 17-11-2025.
//

#include "ABB.h"
#include <iostream>

/**
 * Constructor que inicializa el arbol vacio
 */
ABB::ABB() {
    raiz = nullptr;
}

/**
 * Inserta un nuevo nodo en el ABB manteniendo la propiedad de orden
 * Utiliza paso por referencia (&) para modificar directamente el puntero
 * Si el asiento ya existe, no hace nada (no permite duplicados)
 */
void ABB::insertarRec(NodoABB *&nodo, int idAsiento, Asistente *cliente) {
    if (nodo == nullptr) {
        // Caso base: posición encontrada, crear nuevo nodo
        nodo = new NodoABB(idAsiento, cliente);
    } else if (idAsiento < nodo->getIdAsiento()) {
        // Valor menor: insertar en subárbol izquierdo
        insertarRec(nodo->getIzquierdo(), idAsiento, cliente);
    } else if (idAsiento > nodo->getIdAsiento()) {
        // Valor mayor: insertar en subárbol derecho
        insertarRec(nodo->getDerecho(), idAsiento, cliente);
    }
    // Si idAsiento == nodo->getIdAsiento(), no se inserta (duplicado)
}

/**
 * Busca un nodo en el ABB por su id de asiento
 * Retorna nullptr si no se encuentra el asiento
 */
NodoABB * ABB::buscarRec(NodoABB *nodo, int idAsiento) {
    if (nodo == nullptr) {
        // Caso base: no encontrado
        return nullptr;
    }

    if (idAsiento == nodo->getIdAsiento()) {
        // Encontrado: retornar el nodo
        return nodo;
    } else if (idAsiento < nodo->getIdAsiento()) {
        // Buscar en subarbol izquierdo
        return buscarRec(nodo->getIzquierdo(), idAsiento);
    } else {
        // Buscar en subarbol derecho
        return buscarRec(nodo->getDerecho(), idAsiento);
    }
}

/**
 * Recorrido in-orden del ABB: muestra asientos en orden ascendente
 * Patron: Izquierda -> Raiz -> Derecha
 * Util para debugging y verificación del estado de las entradas
 */
void ABB::inOrdenRec(NodoABB *nodo) {
    if (nodo != nullptr) {
        // Recorrer subárbol izquierdo
        inOrdenRec(nodo->getIzquierdo());

        // Procesar nodo actual
        std::cout << "Asiento: " << nodo->getIdAsiento() << "- Estado" << nodo->getEstado() << std::endl;

        // Recorrer subárbol derecho
        inOrdenRec(nodo->getDerecho());
    }
}

/**
 * Metodo publico que inicia la inserción desde la raiz
 * Todas las entradas validas del archivo se insertan aqui
 */
void ABB::insertar(int idAsiento, Asistente *cliente) {
    insertarRec(raiz, idAsiento, cliente);
}

/**
 * Metodo publico que inicia la busqueda desde la raiz
 * Utilizado para validar entradas durante el ingreso al concierto
 */
NodoABB * ABB::buscar(int idAsiento) {
    return buscarRec(raiz, idAsiento);
}

/**
 * Marca una entrada como usada cambiando su estado
 * No elimina el nodo, solo cambia estado de 0 (HABILITADO) a 1 (USADO)
 * Esto permite detectar intentos de usar la misma entrada dos veces
 */
void ABB::marcarUsado(int idAsiento) {
    NodoABB* nodo = buscar(idAsiento);
    if (nodo != nullptr) {
        nodo->setEstado(1);  // 1 = USADO
    }
}

/**
 * Metodo publico que inicia el recorrido in-orden desde la raiz
 * Muestra todos los asientos registrados con sus estados
 */
void ABB::mostrarInOrden() {
    inOrdenRec(raiz);
}
