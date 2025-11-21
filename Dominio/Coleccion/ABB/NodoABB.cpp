//
// Created by er3ck on 17-11-2025.
//

#include "NodoABB.h"

/**
 * Definicion de estados posibles para las entradas del concierto
 * Estas constantes se usan para controlar el ciclo de vida de cada entrada
 */
// ESTADOS
// HABILITADO = 0  - Entrada valida lista para ser usada
// USADO = 1       - Entrada ya validada, asistente ingreso al concierto
// RECHAZADO = 2   - Entrada invalida o rechazada por el sistema

/**
 * Constructor que inicializa un nodo del ABB con una entrada valida
 * Estado inicial siempre es HABILITADO (0), indicando que la entrada
 * está lista para ser validada cuando el asistente llegue a la puerta
 */
NodoABB::NodoABB(int idAsiento, Asistente* cliente) {
    this->idAsiento = idAsiento;     // numero de asiento unico
    this->cliente = cliente;          // Referencia al asistente propietario
    this->estado = 0;                 // 0 = HABILITADO (entrada válida no usada)
    this->izquierdo = nullptr;       // Sin hijo izquierdo inicialmente
    this->derecho = nullptr;         // Sin hijo derecho inicialmente
}

/**
 * Retorna el número de asiento (clave del nodo)
 * Usado para comparaciones en busquedas e inserciones del ABB
 */
int NodoABB::getIdAsiento() {
    return this->idAsiento;
}

/**
 * Retorna el puntero al asistente asociado a esta entrada
 * Permite acceder a toda la informacion del asistente (nombre, VIP, etc.)
 */
Asistente * NodoABB::getCliente() {
    return this->cliente;
}

/**
 * Retorna el estado actual de la entrada
 * 0 = HABILITADO: Puede usarse
 * 1 = USADO: Ya fue validada y usada
 * 2 = RECHAZADO: Entrada inválida
 */
int NodoABB::getEstado() {
    return this->estado;
}

/**
 * Retorna referencia al puntero del hijo izquierdo
 * La referencia (&) permite modificar directamente el puntero en insercion recursiva
 * Esto evita necesidad de retornar y reasignar el nodo en cada nivel de recursion
 */
NodoABB *&NodoABB::getIzquierdo() {
    return this->izquierdo;
}

/**
 * Retorna referencia al puntero del hijo derecho
 * La referencia (&) permite modificar directamente el puntero en inserción recursiva
 * Mantiene eficiencia en la insercion sin necesidad de copias de punteros
 */
NodoABB *&NodoABB::getDerecho() {
    return this->derecho;
}

/**
 * Modifica el estado de la entrada sin eliminar el nodo
 * Este metodo permite mantener historial completo del concierto
 *
 * - setEstado(1) cuando un asistente ingresa con entrada valida
 * - setEstado(2) si se detecta una entrada fraudulenta
 *
 * El nodo permanece en el ABB para detectar intentos de reutilizar entradas
 */
void NodoABB::setEstado(int nuevo) {
    this->estado = nuevo;
}
