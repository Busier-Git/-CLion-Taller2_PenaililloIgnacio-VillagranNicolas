#ifndef UNTITLED8_SISTEMACONCIERTO_H
#define UNTITLED8_SISTEMACONCIERTO_H

#include <vector>
#include "../Dominio/Coleccion/Cola.h"
#include "../Dominio/Coleccion/ABB/ABB.h"
#include "../Dominio/Coleccion/Enhebrado/ArbolEnhebrado.h"

/**
 * @class SistemaConcierto
 * @brief Sistema principal de gestion del concierto
 *
 * Coordina las tres estructuras de datos principales:
 * 1. Cola FIFO: Fila de ingreso de asistentes (orden de llegada)
 * 2. ABB: Registro de entradas validas para validacion
 * 3. Arbol Enhebrado: Asientos ocupados en orden ascendente
 *
 * - Carga datos del archivo asistentes.txt
 * - Procesa ingreso validando entradas contra el ABB
 * - Marca entradas como usadas (sin eliminarlas del ABB)
 * - Registra asistentes validados en arbol enhebrado
 * - Gestiona merchandising con criterio aleatorio
 */
class SistemaConcierto {
private:
    // Estructuras de datos principales
    Cola* colaIngreso;  // Cola de asistentes esperando validacion
    ABB* abbEntradas;  // ABB de entradas validas (por ID asiento)
    ArbolEnhebrado* arbolAsientos;  // Arbol enhebrado de asientos ocupados

    // Listas auxiliares para clasificación
    std::vector<Asistente*> asistentesIngresados; // Asistentes que pasaron validacion
    std::vector<Asistente*> asistentesRechazados; // Asistentes con entrada invalida/duplicada
    std::vector<Asistente*> asistentesTodos; // Todos los asistentes del archivo

    // Estadistica de merchandising
    int interesadosMerchandising;  // Cantidad de personas interesadas en comprar

public:
    /**
     * @brief Constructor del sistema
     * Inicializa las tres estructuras de datos y carga el archivo automaticamente
     */
    SistemaConcierto();

    /**
     * @brief Carga el archivo asistentes.txt y llena las estructuras iniciales
     *
     * Proceso:
     * 1. Lee cada línea del archivo CSV
     * 2. Crea objetos Asistente
     * 3. Agrega TODOS a la cola de ingreso
     * 4. Agrega solo entradas validas al ABB (entrada="si" y asiento>0)
     * 5. Almacena todos en el vector asistentesTodos
     */
    void lecturaArchivo();

    /**
     * @brief Procesa el ingreso al concierto de todos los asistentes en la cola
     *
     * 1. Desencolar asistente (FIFO)
     * 2. Verificar si tiene entrada valida (entrada="si" y asiento>0)
     * 3. Buscar entrada en el ABB
     * 4. Si existe y está HABILITADA (estado=0):
     *    - Marcar como USADA (estado=1) en el ABB
     *    - Insertar en árbol enhebrado
     *    - Agregar a lista de ingresados
     * 5. Si no existe o ya está usada:
     *    - Agregar a lista de rechazados (intento de colarse)
     *
     * No se eliminan nodos del ABB, solo se cambia estado
     */
    void ingresoConcierto();

    /**
     * @brief Simula venta de merchandising con selección aleatoria
     * @param stock Cantidad inicial de productos disponibles
     * @return Cantidad de compras realizadas
     *
     * Proceso:
     * 1. Seleccionar aleatoriamente ~50% de los ingresados (std::random_device)
     * 2. Agregarlos a una cola de merchandising
     * 3. Procesar cola FIFO hasta agotar stock
     * 4. Retornar cantidad vendida
     */
    int merchandising(int stock);

    /**
     * @brief Obtiene la lista de asistentes que ingresaron al concierto
     * @return Vector con punteros a los asistentes validados
     */
    std::vector<Asistente*> getIngresados();

    /**
     * @brief Obtiene la lista de asistentes rechazados
     * @return Vector con punteros a los asistentes con entrada invalida/duplicada
     */
    std::vector<Asistente*> getRechazados();

    /**
     * @brief Obtiene la lista completa de asistentes del archivo
     * @return Vector con todos los asistentes procesados
     */
    std::vector<Asistente*> getTodos();

    /**
     * @brief Obtiene el arbol enhebrado de asientos ocupados
     * @return Puntero al arbol enhebrado
     *
     * Permite a la vista hacer recorrido in-orden para mostrar asientos
     */
    ArbolEnhebrado* getArbolAsientos();

    /**
     * @brief Obtiene el total de asistentes procesados
     * @return Cantidad total de asistentes en el archivo
     */
    int getTotalProcesados();

    /**
     * @brief Obtiene el total de asistentes que ingresaron
     * @return Cantidad de asistentes validados
     */
    int getTotalIngresados();

    /**
     * @brief Obtiene el total de asistentes rechazados
     * @return Cantidad de asistentes con entrada inválida
     */
    int getTotalRechazados();

    /**
     * @brief Obtiene la cantidad de personas interesadas en merchandising
     * @return Cantidad de asistentes que quisieron comprar productos
     */
    int getInteresadosMerchandising();

    /**
     * @brief Valida que la entrada del usuario sea un número entero
     * @param numero Variable donde se almacenará el número leido
     * @return El número validado, -1 si la entrada es invalida
     */
    int verificarNumero(int numero);

    /**
     * @brief Destructor del sistema
     */
    ~SistemaConcierto();
};

#endif //UNTITLED8_SISTEMACONCIERTO_H
