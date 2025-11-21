#include <iostream>

#include "Servicio/SistemaConcierto.h"
#include "Vista/VistaConcierto.h"
/**
* Taller 2
 * Estructura de Datos - II Semestre 2025
 * Universidad Católica del Norte
 *
 * Integrantes:
 * - Ignacio Peñailillo (ignacio.penailillo@alumnos.ucn.cl)
 * - Nicolas Villagran (nicolas.villagran@alumnos.ucn.cl)
 *
 * Profesor: Pablo Julio Vitalic
 * Ayudante: Edgardo Ortiz González
 * Fecha: Noviembre 2025
 */
int main() {
    SistemaConcierto parteTrasera;
    VistaConcierto parteFrontal(parteTrasera);
    parteFrontal.iniciar();
}
