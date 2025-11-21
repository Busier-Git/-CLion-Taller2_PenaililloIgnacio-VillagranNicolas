#include "Asistente.h"
#include <string>

/**
 * Constructor que inicializa los atributos del asistente
 * con los valores proporcionados desde el archivo
 */
Asistente::Asistente(int id, std::string nombre, std::string entrada, int idAsiento, std::string vip) {
    this->id = id;
    this->nombre = nombre;
    this->entrada = entrada;
    this->idAsiento = idAsiento;
    this->vip = vip;
}

/**
 * Retorna el id único del asistente
 */
int Asistente::getId() {
    return this->id;
}

/**
 * Retorna el nombre del asistente
 */
std::string Asistente::getNombre() {
    return this->nombre;
}

/**
 * Retorna el estado de entrada del asistente
 * Utilizado para validar si tiene derecho a ingresar al concierto
 */
std::string Asistente::getEntrada() {
    return this->entrada;
}

/**
 * Retorna el número de asiento asignado al asistente
 * Este valor se usa en el ABB de validación
 */
int Asistente::getIdAsiento() {
    return this->idAsiento;
}

/**
 * Retorna la categoría VIP del asistente
 * Utilizado para mostrar privilegios en la visualización del estadio
 */
std::string Asistente::getVip() {
    return this->vip;
}
