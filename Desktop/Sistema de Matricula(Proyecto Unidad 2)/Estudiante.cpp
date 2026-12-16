#include "Estudiante.h"
#include <iostream>

Estudiante::Estudiante(const std::string& id, const std::string& nombre, int cicloActual,
                       int creditosBase, int creditosExtra)
    : Usuario(id, nombre), cicloActual(cicloActual), creditosBase(creditosBase),
      creditosExtra(creditosExtra), matriculaConfirmada(false) {} // Inicia sin confirmar

void Estudiante::mostrarMenu() {
    int op = -1; // Opción elegida en el menú del estudiante
    do {
        std::cout << "\n--- MENU ESTUDIANTE: " << nombre << " (" << id << ") ---" << std::endl; // Muestra datos del alumno
        std::cout << "Tipo: " << getTipoEstudiante() << " | Limite creditos: " << getLimiteCreditos()
                  << " | Confirmada: " << (matriculaConfirmada ? "Si" : "No") << std::endl; // Resumen de estado
        std::cout << "1. Ver secciones disponibles" << std::endl; // Opción para consultar secciones
        std::cout << "2. Agregar seccion a mi matricula" << std::endl; // Opción para inscribir sección
        std::cout << "3. Quitar seccion de mi matricula" << std::endl; // Opción para retirar sección
        std::cout << "4. Confirmar matricula" << std::endl; // Opción para cerrar matrícula
        std::cout << "0. Volver al menu principal" << std::endl; // Regresa al selector de roles
        std::cout << "Opcion: ";
        std::cin >> op; // Lee la opción del estudiante

        if (op == 1) {
            std::cout << "[Info] Consultar secciones desde SistemaMatriculas." << std::endl; // Placeholder hasta conectar sistema
        } else if (op == 2) {
            std::cout << "[Info] Agregar seccion validando cupo, cruce y creditos." << std::endl; // Placeholder de acción
        } else if (op == 3) {
            std::cout << "[Info] Quitar seccion si la matricula aun no esta confirmada." << std::endl; // Placeholder de acción
        } else if (op == 4) {
            confirmarMatricula(); // Confirma la matrícula del estudiante
        } else if (op != 0) {
            std::cout << "Opcion no valida." << std::endl; // Entrada fuera de rango
        }
    } while (op != 0); // Repite hasta elegir 0
}

int Estudiante::getLimiteCreditos() const {
    return creditosBase + creditosExtra; // Suma créditos base más cualquier sobrecupo aprobado
}

bool Estudiante::estaConfirmada() const {
    return matriculaConfirmada; // Retorna el estado de confirmación
}

void Estudiante::confirmarMatricula() {
    if (matriculaConfirmada) {
        std::cout << "La matricula ya estaba confirmada." << std::endl; // Evita reconfirmar
        return;
    }
    matriculaConfirmada = true; // Marca como confirmada
    std::cout << "Matricula confirmada con exito." << std::endl;
}

bool Estudiante::operator==(const Estudiante& otro) const {
    return this->id == otro.id; // Dos estudiantes son iguales si comparten el mismo ID
}
