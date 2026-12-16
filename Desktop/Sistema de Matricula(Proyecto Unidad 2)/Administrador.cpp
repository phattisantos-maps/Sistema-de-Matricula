#include "Administrador.h"
#include <iostream>
#include <string>

Administrador::Administrador(const std::string& id, const std::string& nombre)
    : Usuario(id, nombre) {} // Inicializa atributos heredados de Usuario

void Administrador::mostrarMenu() {
    int op = -1; // Opción elegida por el administrador
    do {
        std::cout << "\n--- MENU ADMINISTRADOR: " << nombre << " (" << id << ") ---" << std::endl; // Encabezado del rol
        std::cout << "1. Configurar ciclo" << std::endl; // Abre flujo de configuración de ciclo
        std::cout << "2. Crear curso" << std::endl; // Abre flujo de creación de curso
        std::cout << "3. Crear turno / seccion" << std::endl; // Abre flujo de creación de sección/turno
        std::cout << "4. Editar cupo de seccion" << std::endl; // Abre flujo para cambiar cupo
        std::cout << "5. Otorgar sobrecupo a estudiante" << std::endl; // Abre flujo para dar sobrecupo
        std::cout << "0. Volver al menu principal" << std::endl; // Vuelve al selector principal
        std::cout << "Opcion: ";
        std::cin >> op; // Lee la opción

        if (op == 1) {
            int ciclo, limiteBase, estadoInt; // Variables temporales para leer por consola
            std::cout << "Numero de ciclo: ";
            std::cin >> ciclo; // Lee el ciclo
            std::cout << "Limite de creditos base: ";
            std::cin >> limiteBase; // Lee el límite base
            std::cout << "Ciclo activo (1 = Si, 0 = No): ";
            std::cin >> estadoInt; // Lee el estado como entero
            configurarCiclo(ciclo, limiteBase, estadoInt == 1); // Llama al método con bool
        } else if (op == 2) {
            std::string codigo, nombreCurso; // Datos del curso
            int creditos; // Créditos del curso
            std::cin.ignore(); // Limpia salto de línea pendiente
            std::cout << "Codigo del curso: ";
            std::getline(std::cin, codigo); // Lee código
            std::cout << "Nombre del curso: ";
            std::getline(std::cin, nombreCurso); // Lee nombre con espacios
            std::cout << "Creditos: ";
            std::cin >> creditos; // Lee créditos
            crearCurso(codigo, nombreCurso, creditos); // Crea el curso
        } else if (op == 3) {
            std::string codCurso, turno, docId, dia; // Datos de la sección
            int hInicio, hFin, cupo; // Horario y cupo
            std::cin.ignore(); // Limpia buffer antes de getline
            std::cout << "Codigo del curso: ";
            std::getline(std::cin, codCurso); // Lee código del curso
            std::cout << "Turno (ej. Manana/Tarde): ";
            std::getline(std::cin, turno); // Lee turno
            std::cout << "ID del docente: ";
            std::getline(std::cin, docId); // Lee ID del docente
            std::cout << "Dia (ej. Lunes): ";
            std::getline(std::cin, dia); // Lee día
            std::cout << "Hora inicio (ej. 8): ";
            std::cin >> hInicio; // Lee hora de inicio
            std::cout << "Hora fin (ej. 10): ";
            std::cin >> hFin; // Lee hora de fin
            std::cout << "Cupo maximo: ";
            std::cin >> cupo; // Lee cupo máximo
            crearTurno(codCurso, turno, docId, dia, hInicio, hFin, cupo); // Crea el turno
        } else if (op == 4) {
            std::string codSeccion; // Código de sección a modificar
            int nuevoCupo; // Nuevo cupo máximo
            std::cin.ignore(); // Limpia salto de línea
            std::cout << "Codigo de seccion: ";
            std::getline(std::cin, codSeccion); // Lee código de sección
            std::cout << "Nuevo cupo maximo: ";
            std::cin >> nuevoCupo; // Lee nuevo cupo
            editarCupo(codSeccion, nuevoCupo); // Actualiza el cupo
        } else if (op == 5) {
            std::string estId, resolucion; // ID del estudiante y resolución
            int extra; // Créditos adicionales
            std::cin.ignore(); // Limpia salto de línea
            std::cout << "ID del estudiante: ";
            std::getline(std::cin, estId); // Lee ID del estudiante
            std::cout << "Creditos extra: ";
            std::cin >> extra; // Lee créditos extra
            std::cin.ignore(); // Limpia salto de línea antes de leer resolución
            std::cout << "Numero de resolucion: ";
            std::getline(std::cin, resolucion); // Lee resolución
            otorgarSobrecupo(estId, extra, resolucion); // Otorga el sobrecupo
        } else if (op != 0) {
            std::cout << "Opcion no valida." << std::endl; // Aviso de opción inválida
        }
    } while (op != 0); // Sale al elegir 0
}

void Administrador::configurarCiclo(int ciclo, int limiteBase, bool activo) {
    std::cout << "Ciclo " << ciclo << " configurado | Limite base: " << limiteBase
              << " | Activo: " << (activo ? "Si" : "No") << std::endl; // Confirma configuración por consola
}

void Administrador::crearCurso(const std::string& codigo, const std::string& nombre, int creditos) {
    std::cout << "Curso creado: [" << codigo << "] " << nombre << " (" << creditos << " creditos)." << std::endl; // Confirma creación de curso
}

bool Administrador::crearTurno(const std::string& codigoCurso, const std::string& turno, const std::string& docenteId,
                               const std::string& dia, int horaInicio, int horaFin, int cupoMaximo) {
    if (horaFin <= horaInicio || cupoMaximo <= 0) {
        std::cout << "Datos de horario o cupo invalidos." << std::endl; // Valida rango horario y cupo positivo
        return false;
    }
    std::cout << "Turno creado para curso " << codigoCurso << " (" << turno << ", " << dia << " "
              << horaInicio << "-" << horaFin << ", cupo " << cupoMaximo << ", docente " << docenteId << ")." << std::endl; // Confirma creación
    return true;
}

bool Administrador::editarCupo(const std::string& codigoSeccion, int nuevoCupo) {
    if (nuevoCupo <= 0) {
        std::cout << "El cupo debe ser mayor a 0." << std::endl; // Evita cupos inválidos
        return false;
    }
    std::cout << "Cupo de seccion " << codigoSeccion << " actualizado a " << nuevoCupo << "." << std::endl; // Confirma cambio
    return true;
}

bool Administrador::otorgarSobrecupo(const std::string& estudianteId, int extra, const std::string& resolucion) {
    if (extra <= 0 || resolucion.empty()) {
        std::cout << "Sobrecupo o resolucion invalidos." << std::endl; // Valida datos mínimos
        return false;
    }
    std::cout << "Sobrecupo de +" << extra << " creditos otorgado a " << estudianteId
              << " bajo resolucion " << resolucion << "." << std::endl; // Confirma sobrecupo
    return true;
}
