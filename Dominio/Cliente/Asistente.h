//
// Created by er3ck on 14-11-2025.
//

#ifndef UNTITLED8_ASISTENTE_H
#define UNTITLED8_ASISTENTE_H

#include <string>

/**
 * @class Asistente
 * @brief Representa un asistente al concierto
 *
 * Esta clase almacena toda la información relevante de un asistente:
 * id, nombre, estado de entrada, asiento asignado y categoría VIP.
 * Se utiliza para gestionar el ingreso al concierto y la validación de entradas.
 */
class Asistente {
private:
    int id;                  // Id único del asistente
    std::string nombre;      // Nombre del asistente
    std::string entrada;     // Estado de entrada: "si" tiene entrada válida, "no" sin entrada
    int idAsiento;          // Número de asiento asignado (0 si no tiene asiento)
    std::string vip;        // Categoría: "si" es VIP, "no" es regular

public:
    /**
     * @brief Constructor de Asistente
     * @param id Id único del asistente
     * @param nombre Nombre del asistente
     * @param entrada Estado de entrada ("si" o "no")
     * @param idAsiento Número de asiento asignado
     * @param vip Categoría VIP ("si" o "no")
     */
    Asistente(int id, std::string nombre, std::string entrada, int idAsiento, std::string vip);

    /**
     * @brief Obtiene el ID del asistente
     * @return ID del asistente
     */
    int getId();

    /**
     * @brief Obtiene el nombre del asistente
     * @return Nombre del asistente
     */
    std::string getNombre();

    /**
     * @brief Obtiene el estado de entrada del asistente
     * @return "si" si tiene entrada válida, "no" en caso contrario
     */
    std::string getEntrada();

    /**
     * @brief Obtiene el número de asiento asignado
     * @return Número de asiento (0 si no tiene asiento asignado)
     */
    int getIdAsiento();

    /**
     * @brief Obtiene la categoría VIP del asistente
     * @return "si" si es VIP, "no" si es regular
     */
    std::string getVip();
};

#endif //UNTITLED8_ASISTENTE_H
