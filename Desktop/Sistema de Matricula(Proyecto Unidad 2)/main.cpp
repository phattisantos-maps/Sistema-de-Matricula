#include <iostream>
#include "Administrador.h"
#include "Docente.h"
#include "Estudianteregular.h"
#include "SistemaMatriculas.h"

int main() {
    SistemaMatriculas sistema;
    sistema.inicializarDatosPredeterminados();
    sistema.exportarReporteTxt("reporte.txt");

    Administrador admin("ADM-01", "Administrador Principal", &sistema);
    Docente docente("DOC-01", "Maria Lopez", &sistema);
    EstudianteRegular estudiante("EST-01", "Estudiante Regular", 1, 22, 0); // Instancia de EstudianteRegular
    estudiante.setSistema(&sistema);

    int rol = -1; // Guarda el rol elegido por el usuario
    do {
        std::cout << "\n===============================" << std::endl; // Encabezado principal
        std::cout << "   SISTEMA DE MATRICULA (POO)   " << std::endl; // Título del sistema
        std::cout << "===============================" << std::endl;
        std::cout << "1. Administrador" << std::endl; // Entra directo al menú de Administrador
        std::cout << "2. Docente" << std::endl; // Entra a lista de docentes y carga asignada
        std::cout << "3. Estudiante" << std::endl; // Entra a lista/registro de estudiantes y matrícula
        std::cout << "0. Salir" << std::endl; // Cierra el programa
        std::cout << "Seleccione su rol: ";
        std::cin >> rol; // Lee la opción

        if (rol == 1) {
            admin.mostrarMenu(); // Ejecuta el menú de Administrador
        } else if (rol == 2) {
            docente.mostrarMenu(); // Ejecuta el menú de Docente
        } else if (rol == 3) {
            estudiante.mostrarMenu(); // Ejecuta el menú de Estudiante
        } else if (rol != 0) {
            std::cout << "Rol no valido." << std::endl; // Aviso si ingresa otro número
        }
    } while (rol != 0); // Repite hasta elegir 0

    if (!sistema.exportarReporteTxt("reporte.txt")) {
        std::cerr << "No se pudo actualizar reporte.txt al cerrar el sistema." << std::endl;
    }
    std::cout << "Saliendo del sistema..." << std::endl; // Mensaje de cierre
    return 0; // Finalización limpia
}
