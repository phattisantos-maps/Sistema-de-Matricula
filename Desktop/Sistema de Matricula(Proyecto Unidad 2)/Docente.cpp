#include "Docente.h"
#include <iostream>

Docente::Docente(const std::string& id, const std::string& nombre)
    : Usuario(id, nombre) {} // Pasa id y nombre al constructor de Usuario

void Docente::mostrarMenu() {
    int op = -1; // Guarda la selección del menú
    do {
        std::cout << "\n--- MENU DOCENTE: " << nombre << " (" << id << ") ---" << std::endl; // Encabezado con datos del docente
        std::cout << "1. Ver carga asignada" << std::endl; // Muestra carga horaria/secciones
        std::cout << "0. Volver al menu principal" << std::endl; // Regresa al menú principal
        std::cout << "Opcion: ";
        std::cin >> op; // Lee la opción

        if (op == 1) {
            verCargaAsignada(); // Ejecuta consulta de carga asignada
        } else if (op != 0) {
            std::cout << "Opcion no valida." << std::endl; // Maneja opción inválida
        }
    } while (op != 0); // Sale al elegir 0
}

void Docente::verCargaAsignada() const {
    std::cout << "Carga asignada para el docente " << nombre << " [" << id << "]." << std::endl; // Muestra cabecera de carga
    std::cout << "(Conectar con las secciones donde docenteId == id en SistemaMatriculas)" << std::endl; // Aviso para enlazar secciones
}
