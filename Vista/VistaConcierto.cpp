//
// Created by er3ck on 14-11-2025.
//

#include "VistaConcierto.h"
#include <iomanip>
#include <iostream>

/**
 * Constructor que vincula la vista con el sistema
 * Usa lista de inicialización para asignar la referencia
 */
VistaConcierto::VistaConcierto(SistemaConcierto &sistemaConcierto)
    : sistemaConcierto(sistemaConcierto) {}

/**
 * Punto de entrada de la interfaz de usuario
 * Delega al menu principal
 */
void VistaConcierto::iniciar() {
    this->menu();
}

/**
 * Menu principal de la aplicacion
 *
 * Loop que:
 * 1. Muestra opciones disponibles
 * 2. Lee y valida entrada del usuario
 * 3. Ejecuta la opción seleccionada
 * 4. Controla flujo de navegación
 *
 * Variable concierto: Controla si ya se inicio el concierto
 * (necesario para habilitar opción de merchandising)
 */
void VistaConcierto::menu() {
    bool menu = true;
    bool concierto = false;  // Flag: Ya se inició el concierto?

    while (menu) {
        // Mostrar encabezado del menú
        separador();
        std::cout << "============ MENU PRINCIPAL ==============" << std::endl;
        separador();

        // Mostrar opciones
        std::cout << "1. INICIAR CONCIERTO" << std::endl;
        std::cout << "2. COMPRA DE MERCHANDISING" << std::endl;
        std::cout << "3. SALIR" << std::endl;
        separador();

        // Leer y validar entrada
        int opcion = sistemaConcierto.verificarNumero(opcion);

        // Procesar opcion seleccionada
        switch (opcion) {
            case 1: {
                // Opcion 1: Iniciar proceso de ingreso al concierto
                iniciarConcierto();
                concierto = true;  // Habilitar opción de merchandising
                break;
            }
            case 2: {
                // Opción 2: Merchandising (solo si ya inicio el concierto)
                if (concierto == false) {
                    std::cout << "Debes iniciar un concierto primero" << std::endl;
                    break;
                }
                merchandising();
                break;
            }
            case 3: {
                // Opcion 3: Salir de la aplicacion
                std::cout << "=======HASTA LUEGO=======" << std::endl;
                exit(0);  // Terminar programa
            }
            default: {
                // Entrada invalida
                std::cout << "Ingrese un numero valido" << std::endl;
            }
        }
    }
}

/**
 * Ejecuta el proceso completo de ingreso al concierto
 *
 * Secuencia con pausas interactivas:
 * 1. Anuncio de inicio
 * 2. Procesamiento de la cola (validación ABB + registro en enhebrado)
 * 3. Visualización de asientos ocupados (gráfico + recorrido)
 * 4. Listas de ingresados y rechazados
 * 5. Estadisticas del proceso
 *
 * Las pausas (std::cin.get()) mejoran la experiencia de usuario,
 * permitiendo leer cada sección antes de continuar
 */
void VistaConcierto::iniciarConcierto() {
    separador();
    std::cout << "========= INICIANDO CONCIERTO.... ========" << std::endl;
    separador();

    // Pausa antes de procesar
    std::cout << "Presione enter para ver el resumen del concierto" << std::endl;
    std::cin.get();

    // PROCESAMIENTO: Validar entradas y registrar asientos
    sistemaConcierto.ingresoConcierto();

    std::cout << "" << std::endl;
    separador();
    std::cout << "======== RESUMEN CONCIERTO ========" << std::endl;
    separador();

    // 1. Mostrar mapa de asientos
    mostrarAsientos();

    // Pausa antes de lista de rechazados
    std::cout << "Presione enter para ver la lista de ingresados y rechazados" << std::endl;
    std::cin.get();

    // 2. Mostrar listas de ingresados/rechazados
    mostrarListaIngresadosYRechazados();

    // Pausa antes de estadísticas
    std::cout << "Presione enter para ver las estadisticas de compras en puerta" << std::endl;
    std::cin.get();

    // 3. Mostrar estadisticas
    mostrarEstadisticasCompras();
}

/**
 * Visualiza los asientos ocupados en dos formatos:
 *
 * 1. GRAFICO VISUAL:
 *    - Formato: [ASIENTO-TIPO]
 *    - VIP o GEN (General)
 *    - 6 asientos por línea
 *    - Orden: Según procesamiento FIFO
 *
 * 2. RECORRIDO DETALLADO:
 *    - Arbol enhebrado in-orden
 *    - Orden ascendente por número de asiento
 *    - Información completa de cada asistente
 */
void VistaConcierto::mostrarAsientos() {
    std::cout << "1. MAPA ASIENTOS OCUPADOS" << std::endl;
    std::vector<Asistente*> ingresados = sistemaConcierto.getIngresados();

    // Verificar si hay asientos ocupados
    if (ingresados.empty()) {
        std::cout << "No hay asientos ocupados" << std::endl;
        return;
    }

    std::cout << "" << std::endl;
    separador();
    std::cout << "======== ESCENARIO ========" << std::endl;
    separador();

    // Generar grafico visual de asientos
    int contador = 0;
    for (int i = 0; i < ingresados.size(); i++) {
        Asistente* c = ingresados[i];

        // Formato: [XXXX-TIPO]
        std::cout << "[" << std::setw(4) << c->getIdAsiento();

        // Determinar tipo: VIP o GEN (General)
        if (c->getVip() == "si") {
            std::cout << "-VIP]";
        } else {
            std::cout << "-GEN]";
        }

        // 6 asientos por línea
        contador++;
        if (contador % 6 == 0) {
            std::cout << std::endl;
        }
    }

    std::cout << "\n\n=============================" << std::endl;

    // Pausa antes del recorrido detallado
    std::cout << "Presione enter para ver el recorrido de asientos detallado" << std::endl;
    std::cin.ignore();  // Limpiar buffer
    std::cin.get();

    // Mostrar recorrido in-orden del arbol enhebrado
    std::cout << "Recorrido de asientos detallado" << std::endl;
    sistemaConcierto.getArbolAsientos()->inOrden();
}

/**
 * Muestra las listas de asistentes clasificados
 *
 * INGRESADOS:
 * - Solo se muestra el total
 *
 * RECHAZADOS:
 * - Lista completa con ID, nombre y razon del rechazo
 * - Razones posibles:
 *   * Sin entrada válida (entrada != "si")
 *   * Sin asiento asignado (idAsiento == 0)
 *   * Entrada duplicada (entrada ya usada, intento de colarse)
 */
void VistaConcierto::mostrarListaIngresadosYRechazados() {
    separador();
    std::cout << "2. LISTA DE ASISTENTES" << std::endl;
    separador();

    // Resumen de ingresados
    std::vector<Asistente*> ingresados = sistemaConcierto.getIngresados();
    std::cout << "ASISTENTES INGRESADOS: " << ingresados.size() << std::endl;
    std::cout << "" << std::endl;

    // Detalle de rechazados
    std::vector<Asistente*> rechazados = sistemaConcierto.getRechazados();
    std::cout << "ASISTENTES RECHAZADOS: " << rechazados.size() << std::endl;

    if (rechazados.empty()) {
        std::cout << "No hubo rechazados" << std::endl;
    } else {
        // Listar cada rechazado con su razón
        for (int i = 0; i < rechazados.size(); i++) {
            Asistente* c = rechazados[i];

            // Formato: ID | Nombre | Razón
            std::cout << " " << std::setw(3) << c->getId() << " | "
                     << std::setw(20) << std::left << c->getNombre();

            // Determinar razon del rechazo
            if (c->getEntrada() != "si") {
                std::cout << " | Razon: Sin entrada valida";
            } else if (c->getIdAsiento() == 0) {
                std::cout << "| Razon: Sin asiento asignado";
            } else {
                std::cout << " | Razon: Entrada duplicada";
            }

            std::cout << std::endl;
        }
    }
}

/**
 * Muestra estadisticas generales del proceso de ingreso
 *
 * Muestra:
 * - Total de personas que llegaron al concierto
 * - Cantidad de entradas validadas exitosamente
 * - Cantidad de entradas rechazadas (intentos de colarse)
 */
void VistaConcierto::mostrarEstadisticasCompras() {
    separador();
    std::cout << "3. ESTADISTICAS DE COMPRAS E INGRESO" << std::endl;
    separador();

    // Obtener datos del sistema
    int totalProcesados = sistemaConcierto.getTotalProcesados();
    int totalIngresados = sistemaConcierto.getTotalIngresados();
    int totalRechazados = sistemaConcierto.getTotalRechazados();

    // Mostrar estadisticas
    std::cout << "TOTAL PERSONAS EN FILA: " << totalProcesados << std::endl;
    std::cout << "TOTAL ENTRADAS VALIDAS: " << totalIngresados << std::endl;
    std::cout << "TOTAL ENTRADAS RECHAZADAS: " << totalRechazados << std::endl;
}

/**
 * Simula el proceso de venta de merchandising
 *
 * Proceso:
 * 1. Solicitar stock inicial (validar que sea >= 0)
 * 2. Ejecutar simulacion con criterio aleatorio (50% probabilidad)
 * 3. Mostrar resultados:
 *    - Personas interesadas
 *    - Compras exitosas
 *    - Personas que no pudieron comprar (stock agotado)
 *
 * Solo accesible después de iniciar el concierto
 */
void VistaConcierto::merchandising() {
    separador();
    std::cout << "======== COMPRA DE MERCHANDISING ========" << std::endl;
    separador();

    // Solicitar y validar stock
    int stock = -1;
    std::cout << "Ingrese el stock inicial de productos:";
    stock = sistemaConcierto.verificarNumero(stock);

    if (stock < 0) {
        std::cout << "El stock debe ser un numero positivo" << std::endl;
        return;
    }

    // Informar criterio de selección
    std::cout << "Criterio: Seleccion aleatoria (50% probabilidad)" << std::endl;

    // Ejecutar simulacion
    int comprasRealizadas = sistemaConcierto.merchandising(stock);
    int interesados = sistemaConcierto.getInteresadosMerchandising();
    int sinStock = interesados - comprasRealizadas;

    // Mostrar resultados
    separador();
    std::cout << "======== RESULTADOS MERCHANDISING ========" << std::endl;
    separador();
    std::cout << "Personas interesadas en comprar: " << interesados << std::endl;
    std::cout << "Compras exitosas: " << comprasRealizadas << std::endl;
    std::cout << "Personas sin producto: " << sinStock << std::endl;
    separador();
}

/**
 * Imprime una línea separadora para mejorar legibilidad
 * Consistencia visual en toda la interfaz
 */
void VistaConcierto::separador() {
    std::cout << "==========================================" << std::endl;
}
