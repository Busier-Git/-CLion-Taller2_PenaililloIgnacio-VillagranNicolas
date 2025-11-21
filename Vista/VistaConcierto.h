//
// Created by er3ck on 14-11-2025.
//

#ifndef UNTITLED8_VISTACONCIERTO_H
#define UNTITLED8_VISTACONCIERTO_H

#include "../Servicio/SistemaConcierto.h"

/**
 * @class VistaConcierto
 * @brief Capa de presentacion del sistema de gestion del concierto
 *
 * - Interaccion con el usuario (menus, entrada de datos)
 * - Presentacion de informacion (formateo, visualizacion)
 * - Navegacion entre opciones del sistema
 * - Validacion de entrada del usuario
 *
 * - Esta clase actúa como Vista Y Controlador
 * - SistemaConcierto actúa como Modelo
 */
class VistaConcierto {
private:
    SistemaConcierto& sistemaConcierto;  // Referencia al sistema (lógica de negocio)

public:
    /**
     * @brief Constructor de la vista
     * @param sistemaConcierto Referencia al sistema de gestion del concierto
     *
     * Recibe referencia (no copia) para acceder al mismo objeto del sistema durante toda la ejecución
     */
    VistaConcierto(SistemaConcierto& sistemaConcierto);

    /**
     * @brief Inicia la aplicacion mostrando el menu principal
     *
     * Punto de entrada de la interfaz de usuario
     */
    void iniciar();

    /**
     * @brief Muestra el menú principal y gestiona la navegacion
     *
     * Opciones:
     * 1. Iniciar Concierto - Procesa ingreso y muestra resumen
     * 2. Merchandising - Simula ventas (solo despues de iniciar concierto)
     * 3. Salir - Termina la aplicación
     *
     * Loop principal de la aplicación con validación de entrada
     */
    void menu();

    /**
     * @brief Ejecuta el proceso completo de ingreso al concierto
     *
     * Secuencia:
     * 1. Procesar cola de ingreso (validacion contra ABB)
     * 2. Mostrar mapa de asientos ocupados
     * 3. Mostrar recorrido in-orden del árbol enhebrado
     * 4. Mostrar listas de ingresados y rechazados
     * 5. Mostrar estadisticas generales
     *
     * Incluye pausas interactivas para mejor experiencia de usuario
     */
    void iniciarConcierto();

    /**
     * @brief Muestra el mapa visual de asientos ocupados
     *
     * Visualización:
     * 1. Grafico de asientos en formato [XXXX-VIP] / [XXXX-GEN]
     * 2. Recorrido in-orden detallado (árbol enhebrado)
     *
     * Muestra asientos en orden de procesamiento (FIFO) en el gráfico
     * y en orden ascendente (in-orden) en el recorrido detallado
     */
    void mostrarAsientos();

    /**
     * @brief Muestra las listas de asistentes ingresados y rechazados
     *
     * Para ingresados: Solo cantidad (detalles en mapa de asientos)
     * Para rechazados: Lista completa con razon del rechazo
     *
     * Razones de rechazo:
     * - Sin entrada valida
     * - Sin asiento asignado
     * - Entrada duplicada (intento de colarse)
     */
    void mostrarListaIngresadosYRechazados();

    /**
     * @brief Muestra estadisticas del proceso de ingreso
     *
     * Estadisticas mostradas:
     * - Total de personas procesadas
     * - Total de entradas validas (ingresados)
     * - Total de entradas rechazadas
     *
     * Corresponde a "Estadisticas de compras en puerta" del enunciado
     */
    void mostrarEstadisticasCompras();

    /**
     * @brief Ejecuta la simulacion de venta de merchandising
     *
     * Proceso:
     * 1. Solicitar stock inicial
     * 2. Validar stock (debe ser >= 0)
     * 3. Ejecutar simulación con criterio aleatorio (50%)
     * 4. Mostrar resultados (ventas, sin stock, interesados)
     *
     * Solo disponible despues de iniciar el concierto
     */
    void merchandising();

    /**
     * @brief Imprime una linea separadora visual
     *
     * Usado para mejorar la legibilidad de la interfaz,
     * separando secciones diferentes del output
     */
    void separador();
};

#endif //UNTITLED8_VISTACONCIERTO_H
