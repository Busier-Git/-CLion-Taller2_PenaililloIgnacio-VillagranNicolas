//
// Created by er3ck on 13-11-2025.
//

#include "SistemaConcierto.h"
#include <fstream>
#include <iostream>
#include <random>
#include <sstream>

/**
 * Constructor que inicializa el sistema completo
 *
 * Orden de inicialización:
 * 1. Crear cola de ingreso vacia
 * 2. Crear ABB de entradas vacio
 * 3. Crear árbol enhebrado vacio
 * 4. Cargar automaticamente el archivo de asistentes
 */
SistemaConcierto::SistemaConcierto() {
    colaIngreso = new Cola();
    abbEntradas = new ABB();
    arbolAsientos = new ArbolEnhebrado();
    lecturaArchivo();  // Carga automática al construir el sistema
}

/**
 * Lee el archivo CSV de asistentes y llena las estructuras iniciales
 *
 * Formato del archivo:
 * ID,Nombre,Entrada,ID_Asiento,VIP
 *
 * Proceso:
 * 1. Abrir archivo asistentes.txt
 * 2. Saltar linea de encabezado
 * 3. Por cada linea:
 *    a. Analizar campos separados por comas
 *    b. Convertir tipos (string -> int donde sea necesario)
 *    c. Crear objeto Asistente
 *    d. Agregarlo a la cola (TODOS los asistentes)
 *    e. Si tiene entrada valida, agregarlo al ABB
 * 4. Cerrar archivo
 */
void SistemaConcierto::lecturaArchivo() {
    std::ifstream archivo("asistentes.txt");
    std::string linea;

    if (!archivo.is_open()) {
        std::cerr << "No se pudo leer el archivo." << std::endl;
        return;
    }

    // Saltar línea de encabezado (ID,Nombre,Entrada,ID_Asiento,VIP)
    std::getline(archivo, linea);

    // Procesar cada línea del archivo
    while (std::getline(archivo, linea)) {
        if (linea.empty()) {
            continue;  // Saltar líneas vacías
        }

        // Analizar CSV usando stringstream
        std::stringstream ss(linea);
        std::string idStr, nombre, entrada, idAsientoStr, vip;

        // Leer cada campo separado por comas
        std::getline(ss, idStr, ',');
        std::getline(ss, nombre, ',');
        std::getline(ss, entrada, ',');
        std::getline(ss, idAsientoStr, ',');
        std::getline(ss, vip, ',');

        // Convertir strings a tipos apropiados
        int idCliente = std::atoi(idStr.c_str());

        // Si idAsiento está vacio (sin entrada), asignar 0
        int idAsiento = (idAsientoStr.empty()) ? 0 : std::atoi(idAsientoStr.c_str());

        // Crear objeto Asistente con los datos parseados
        Asistente* cliente = new Asistente(idCliente, nombre, entrada, idAsiento, vip);

        // Almacenar en vector de todos los asistentes
        asistentesTodos.push_back(cliente);

        // Agregar a la cola de ingreso (TODOS, validos e invalidos)
        colaIngreso->agregarAFila(cliente);

        // Agregar al ABB solo si tiene entrada valida
        // (entrada="si" AND asiento asignado > 0)
        if (entrada == "si" && idAsiento > 0) {
            abbEntradas->insertar(idAsiento, cliente);
        }
    }

    archivo.close();
    std::cout << "Archivo leido Correctamente" << std::endl;
}

/**
 * Procesa el ingreso de todos los asistentes al concierto
 *
 * Implementa el algoritmo de validacion principal:
 * - Respeta orden FIFO (quien llega primero, se procesa primero)
 * - Valida contra ABB sin eliminar nodos
 * - Detecta entradas duplicadas (intento de colarse)
 * - Registra asientos ocupados en arbol enhebrado
 *
 * Estados en el ABB:
 * 0 = HABILITADO: Entrada valida no usada
 * 1 = USADO: Entrada ya validada y usada
 * 2 = RECHAZADO: Entrada invalida (no se usa actualmente)
 */
void SistemaConcierto::ingresoConcierto() {
    // Procesar cola completa en orden FIFO
    while (!colaIngreso->estaVacia()) {
        Asistente* actual = colaIngreso->quitarDeFila();

        // Verificar si tiene entrada valida
        if (actual->getEntrada() == "si" && actual->getIdAsiento() > 0) {
            // Buscar la entrada en el ABB
            NodoABB* entradaEnABB = abbEntradas->buscar(actual->getIdAsiento());

            // Validar que exista Y esté en estado HABILITADO (0)
            if (entradaEnABB != nullptr && entradaEnABB->getEstado() == 0) {
                // ENTRADA VÁLIDA: Procesar ingreso

                // 1. Marcar entrada como USADA en el ABB (sin eliminar nodo)
                abbEntradas->marcarUsado(actual->getIdAsiento());

                // 2. Registrar asiento ocupado en arbol enhebrado
                arbolAsientos->insertar(actual);

                // 3. Agregar a lista de ingresados
                asistentesIngresados.push_back(actual);
            } else {
                // ENTRADA DUPLICADA o YA USADA: Intento de colarse
                asistentesRechazados.push_back(actual);
            }
        } else {
            // SIN ENTRADA VÁLIDA: Rechazar directamente
            asistentesRechazados.push_back(actual);
        }
    }
}

/**
 * Simula la venta de merchandising con seleccion aleatoria
 *
 * Criterio: Aproximadamente 50% de los asistentes ingresados
 * quieren comprar productos oficiales del concierto
 *
 * Proceso:
 * 1. Crear cola temporal de merchandising
 * 2. Por cada asistente ingresado:
 *    - Generar número aleatorio 0-99
 *    - Si < 50 (50% probabilidad): agregar a cola
 * 3. Procesar cola FIFO hasta agotar stock
 * 4. Retornar cantidad vendida
 *
 * Usa std::random_device para aleatoriedad
 */
int SistemaConcierto::merchandising(int stock) {
    Cola* colaMerchandising = new Cola();

    // Generador de numeros aleatorios
    std::random_device rd;

    // Seleccion aleatoria: ~50% de probabilidad
    for (int i = 0; i < asistentesIngresados.size(); i++) {
        int random = rd() % 100;  // Numero entre 0-99
        if (random < 50) {  // 50% de probabilidad
            colaMerchandising->agregarAFila(asistentesIngresados[i]);
        }
    }

    // Guardar cantidad de interesados para estadisticas
    interesadosMerchandising = colaMerchandising->getTamano();

    // Procesar ventas FIFO hasta agotar stock
    int comprasRealizadas = 0;
    while (!colaMerchandising->estaVacia() && stock > 0) {
        colaMerchandising->quitarDeFila();
        comprasRealizadas++;
        stock--;
    }

    // Liberar cola temporal de merchandising
    delete colaMerchandising;

    return comprasRealizadas;
}

// ========== GETTERS (Para acceso desde Vista) ==========

/**
 * Retorna lista de asistentes que ingresaron exitosamente
 */
std::vector<Asistente *> SistemaConcierto::getIngresados() {
    return asistentesIngresados;
}

/**
 * Retorna lista de asistentes rechazados (entrada inválida/duplicada)
 */
std::vector<Asistente *> SistemaConcierto::getRechazados() {
    return asistentesRechazados;
}

/**
 * Retorna lista completa de asistentes del archivo
 */
std::vector<Asistente *> SistemaConcierto::getTodos() {
    return asistentesTodos;
}

/**
 * Retorna puntero al árbol enhebrado para recorrido in-orden
 */
ArbolEnhebrado * SistemaConcierto::getArbolAsientos() {
    return arbolAsientos;
}

/**
 * Retorna total de asistentes en el archivo
 */
int SistemaConcierto::getTotalProcesados() {
    return asistentesTodos.size();
}

/**
 * Retorna cantidad de asistentes que ingresaron
 */
int SistemaConcierto::getTotalIngresados() {
    return asistentesIngresados.size();
}

/**
 * Retorna cantidad de asistentes rechazados
 */
int SistemaConcierto::getTotalRechazados() {
    return asistentesRechazados.size();
}

/**
 * Retorna cantidad de personas interesadas en merchandising
 */
int SistemaConcierto::getInteresadosMerchandising() {
    return interesadosMerchandising;
}

/**
 * Valida entrada numerica del usuario
 */
int SistemaConcierto::verificarNumero(int numero) {
    while (true) {
        if (std::cin >> numero) {
            // Descarta cualquier resto de la línea
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return numero;
        } else {
            std::cin.clear();  // Limpia flags de error en cin
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  // Descarta entrada inválida
            return -1;
        }
    }
}

SistemaConcierto::~SistemaConcierto() {
    // Liberar estructuras
    delete colaIngreso;
    delete abbEntradas;
    delete arbolAsientos;

    // Liberar asistentes
    for (int i = 0; i < asistentesTodos.size(); i++) {
        delete asistentesTodos[i];
    }

    // Limpiar vectores
    asistentesIngresados.clear();
    asistentesRechazados.clear();
    asistentesTodos.clear();
}


