#include "Docente.h"
#include "SistemaMatriculas.h"
#include <iostream>

Docente::Docente(const std::string& id, const std::string& nombre)
    : Usuario(id, nombre), sistema(nullptr) {
    agregarDocenteCompartido(id, nombre); // Asegura que el docente inicial exista en la lista compartida
}

Docente::Docente(const std::string& id, const std::string& nombre, SistemaMatriculas* sistema)
    : Usuario(id, nombre), sistema(sistema) {
    agregarDocenteCompartido(id, nombre);
}

std::vector<RegistroDocente>& Docente::obtenerListaCompartida() {
    static std::vector<RegistroDocente> lista; // Persiste durante toda la ejecución del programa
    return lista;
}

void Docente::agregarDocenteCompartido(const std::string& id, const std::string& nombre) {
    if (id.empty() || nombre.empty()) return; // Ignora datos vacíos
    auto& lista = obtenerListaCompartida();
    for (const auto& d : lista) {
        if (d.id == id) return; // Evita duplicar el mismo ID
    }
    lista.push_back({id, nombre}); // Guarda el docente en la lista compartida
}

void Docente::mostrarMenu() {
    if (sistema != nullptr) {
        std::vector<Docente*> docentes;
        for (Usuario* usuario : sistema->getUsuarios()) {
            Docente* registrado = dynamic_cast<Docente*>(usuario);
            if (registrado != nullptr) docentes.push_back(registrado);
        }

        int seleccion = -1;
        do {
            std::cout << "\n=== DOCENTES ===\n";
            for (size_t i = 0; i < docentes.size(); ++i) {
                std::cout << i + 1 << ". [" << docentes[i]->getId() << "] "
                          << docentes[i]->getNombre() << "\n";
            }
            std::cout << "0. Volver al menu principal\nSeleccione: ";
            std::cin >> seleccion;
            if (seleccion >= 1 && seleccion <= static_cast<int>(docentes.size())) {
                Docente* elegido = docentes[seleccion - 1];
                std::cout << "\nCarga de [" << elegido->getId() << "] "
                          << elegido->getNombre() << ":\n";
                bool tieneCarga = false;
                for (SeccionTurno* seccion : sistema->getSecciones()) {
                    if (seccion->getDocenteId() != elegido->getId()) continue;
                    Curso* curso = sistema->buscarCurso(seccion->getCodigoCurso());
                    std::cout << "- " << (curso == nullptr ? "Curso desconocido" : curso->getNombre())
                              << " [" << seccion->getCodigoCurso() << "]"
                              << " | Seccion " << seccion->getCodigoSeccion()
                              << " | " << seccion->getTurno()
                              << " | " << seccion->getDia() << " "
                              << seccion->getHoraInicio() << "-" << seccion->getHoraFin()
                              << " | Cupos " << seccion->getInscritos() << "/"
                              << seccion->getCupoMaximo() << "\n";
                    tieneCarga = true;
                }
                if (!tieneCarga) std::cout << "No tiene secciones asignadas.\n";
            } else if (seleccion != 0) {
                std::cout << "Seleccion no valida.\n";
            }
        } while (seleccion != 0);
        return;
    }

    auto& listaDocentes = obtenerListaCompartida(); // Lee los docentes registrados (incluidos los creados por Admin)

    int sel = -1;
    do {
        std::cout << "\n=== SELECCIONAR DOCENTE ===" << std::endl;
        if (listaDocentes.empty()) {
            std::cout << "(No hay docentes registrados aun. Registre uno en Administrador)" << std::endl; // Aviso si está vacía
        } else {
            for (size_t i = 0; i < listaDocentes.size(); ++i) {
                std::cout << (i + 1) << ". [" << listaDocentes[i].id << "] " << listaDocentes[i].nombre << std::endl; // Muestra cada docente
            }
        }
        std::cout << "0. Volver al menu principal" << std::endl;
        std::cout << "Escoja un docente: ";
        std::cin >> sel;

        if (sel >= 1 && sel <= static_cast<int>(listaDocentes.size())) {
            const auto& elegido = listaDocentes[sel - 1]; // Toma el docente seleccionado
            int subOp = -1;
            do {
                std::cout << "\n--- DOCENTE: [" << elegido.id << "] " << elegido.nombre << " ---" << std::endl;
                std::cout << "1. Ver cursos asignados, horario y cupos" << std::endl;
                std::cout << "0. Volver a la lista de docentes" << std::endl;
                std::cout << "Opcion: ";
                std::cin >> subOp;

                if (subOp == 1) {
                    std::cout << "\nCursos asignados a " << elegido.nombre << " (" << elegido.id << "):" << std::endl;
                    std::cout << "- Curso: Programacion Avanzada | Turno/Seccion: Manana [A] | Horario: Lun 08:00-10:00 | Cupos: 0/30" << std::endl; // Datos base
                } else if (subOp != 0) {
                    std::cout << "Opcion no valida." << std::endl;
                }
            } while (subOp != 0);
        } else if (sel != 0) {
            std::cout << "Seleccion no valida." << std::endl;
        }
    } while (sel != 0);
}

void Docente::verCargaAsignada() const {
    std::cout << "Carga asignada para " << nombre << " [" << id << "]." << std::endl; // Método de consulta general
}
