#include "Administrador.h"
#include <iostream>
#include <fstream>
#include <limits>
#include <string>
#include "Docente.h" // Necesario para guardar el docente en la lista compartida
#include "SistemaMatriculas.h"
#include <fstream>   // Necesario para crear y escribir reporte.txt


Administrador::Administrador(const std::string& id, const std::string& nombre)
    : Usuario(id, nombre), sistema(nullptr) {}

Administrador::Administrador(const std::string& id, const std::string& nombre, SistemaMatriculas* sistema)
    : Usuario(id, nombre), sistema(sistema) {}

void Administrador::mostrarMenu() {
    int op = -1; // Opción del menú principal de Administrador
    do {
        std::cout << "\n=== MENU ADMINISTRADOR (" << nombre << ") ===" << std::endl; // Título del menú
        std::cout << "1. Configurar ciclo (y cursos / turnos / cupos)" << std::endl; // Submenú jerárquico de ciclo
        std::cout << "2. Registrar docente" << std::endl; // Registra un nuevo docente
        std::cout << "3. Otorgar sobrecupo a estudiante" << std::endl; // Asigna créditos extra a un alumno
        std::cout << "4. Reporte general en TXT" << std::endl; // Genera reporte en archivo de texto
        std::cout << "0. Volver al menu principal" << std::endl; // Regresa al selector de roles
        std::cout << "Opcion: ";
        std::cin >> op; // Lee la opción seleccionada

        if (op == 1) {
            int ciclo, limiteCreditos, activoInt; // Datos generales del ciclo
            std::cout << "\n--- Configurar Ciclo ---" << std::endl; // Submenú nivel 1: Ciclo
            std::cout << "Numero de ciclo: ";
            std::cin >> ciclo; // Lee el número de ciclo
            std::cout << "Limite de creditos del ciclo: ";
            std::cin >> limiteCreditos; // Lee el límite de créditos
            std::cout << "Ciclo abierto (1 = Si, 0 = No): ";
            std::cin >> activoInt; // Lee estado del ciclo
            configurarCiclo(ciclo, limiteCreditos, activoInt == 1); // Guarda configuración del ciclo

            int subOp = -1; // Submenú nivel 2: Configurar cursos dentro del ciclo
            do {
                std::cout << "\n-- Submenu Ciclo " << ciclo << ": Cursos --" << std::endl; // Cabecera de cursos
                std::cout << "1. Configurar / crear curso" << std::endl; // Crea curso y pasa a su sección/docente/cupo
                std::cout << "0. Volver al menu de Administrador" << std::endl; // Sale del submenú de ciclo
                std::cout << "Opcion: ";
                std::cin >> subOp; // Lee subopción

                if (subOp == 1) {
                    std::string codCurso, nombreCurso; // Datos del curso
                    int creditos; // Créditos del curso
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "Nombre del curso: ";
                    std::getline(std::cin, nombreCurso); // Lee nombre del curso
                    std::cout << "Creditos del curso: ";
                    std::cin >> creditos; // Lee créditos del curso
                    codCurso = sistema != nullptr
                        ? sistema->crearCurso(nombreCurso, creditos)
                        : "";
                    crearCurso(codCurso, nombreCurso, creditos); // Registra el curso con ID automatico

                    std::string idDocente, turno, seccion, dia; // Submenú nivel 3: Docente, turno, sección y cupo
                    int hInicio, hFin, cupoMax; // Horario y cupo máximo
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "\n- Configurar Docente, Turno, Seccion y Cupo -" << std::endl; // Submenú nivel 3
                    if (sistema != nullptr) {
                        std::vector<Docente*> docentes;
                        for (Usuario* usuario : sistema->getUsuarios()) {
                            Docente* docente = dynamic_cast<Docente*>(usuario);
                            if (docente != nullptr) docentes.push_back(docente);
                        }
                        std::cout << "Docentes disponibles:\n";
                        for (size_t i = 0; i < docentes.size(); ++i) {
                            std::cout << i + 1 << ". [" << docentes[i]->getId() << "] "
                                      << docentes[i]->getNombre() << "\n";
                        }
                        int seleccionDocente = 0;
                        std::cout << "Seleccione docente por numero: ";
                        std::cin >> seleccionDocente;
                        if (seleccionDocente < 1 ||
                            seleccionDocente > static_cast<int>(docentes.size())) {
                            std::cout << "Seleccion de docente no valida; se cancela la seccion.\n";
                            continue;
                        }
                        idDocente = docentes[seleccionDocente - 1]->getId();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    } else {
                        std::cout << "ID del docente asignado: ";
                        std::getline(std::cin, idDocente);
                    }
                    std::cout << "Turno (ej. Manana / Tarde / Noche): ";
                    std::getline(std::cin, turno); // Lee turno
                    std::cout << "Codigo de seccion (ej. A / SEC-01): ";
                    std::getline(std::cin, seccion); // Lee sección
                    std::cout << "Dia (ej. Lunes): ";
                    std::getline(std::cin, dia); // Lee día
                    std::cout << "Hora inicio: ";
                    std::cin >> hInicio; // Lee hora de inicio
                    std::cout << "Hora fin: ";
                    std::cin >> hFin; // Lee hora de fin
                    std::cout << "Cupo maximo: ";
                    std::cin >> cupoMax; // Lee cupo máximo

                    bool turnoValido = crearTurno(codCurso, turno + " [" + seccion + "]",
                                                  idDocente, dia, hInicio, hFin, cupoMax);
                    if (turnoValido && sistema != nullptr) {
                        std::string codigoSeccion = sistema->crearSeccion(codCurso, turno + " [" + seccion + "]",
                                                                          idDocente, dia, hInicio, hFin, cupoMax);
                        if (!codigoSeccion.empty()) {
                            std::cout << "Seccion registrada con codigo automatico: " << codigoSeccion << std::endl;
                        }
                    }
                } else if (subOp != 0) {
                    std::cout << "Opcion no valida." << std::endl; // Opción inválida en submenú
                }
            } while (subOp != 0); // Repite hasta volver atrás
        } else if (op == 2) {
            std::string nombreDoc; // Datos del docente nuevo
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Nombre del docente: ";
            std::getline(std::cin, nombreDoc); // Lee nombre del docente
            if (sistema != nullptr) {
                std::string idDoc = sistema->registrarDocente(nombreDoc);
                agregarDocente(idDoc, nombreDoc); // Registra docente con ID automatico
            } else {
                agregarDocente("DOC-AUTO", nombreDoc);
            }
        } else if (op == 3) {
            std::string estId, resolucion; // Datos del sobrecupo
            int extra; // Créditos adicionales
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (sistema != nullptr) {
                std::vector<Estudiante*> estudiantes;
                for (Usuario* usuario : sistema->getUsuarios()) {
                    Estudiante* estudiante = dynamic_cast<Estudiante*>(usuario);
                    if (estudiante != nullptr) estudiantes.push_back(estudiante);
                }
                std::cout << "Estudiantes registrados:\n";
                for (size_t i = 0; i < estudiantes.size(); ++i) {
                    std::cout << i + 1 << ". [" << estudiantes[i]->getId() << "] "
                              << estudiantes[i]->getNombre() << " - "
                              << estudiantes[i]->getTipoEstudiante() << "\n";
                }
                int seleccionEstudiante = 0;
                std::cout << "Seleccione estudiante por numero: ";
                std::cin >> seleccionEstudiante;
                if (seleccionEstudiante < 1 ||
                    seleccionEstudiante > static_cast<int>(estudiantes.size())) {
                    std::cout << "Seleccion no valida.\n";
                    continue;
                }
                estId = estudiantes[seleccionEstudiante - 1]->getId();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            } else {
                std::cout << "ID del estudiante: ";
                std::getline(std::cin, estId);
            }
            std::cout << "Creditos extra (sobrecupo): ";
            std::cin >> extra; // Lee créditos extra
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Numero de resolucion: ";
            std::getline(std::cin, resolucion); // Lee resolución
            otorgarSobrecupo(estId, extra, resolucion); // Otorga sobrecupo
        }else if (op == 4) {
    if (sistema != nullptr && sistema->exportarReporteTxt("reporte.txt")) {
        std::cout << "Archivo 'reporte.txt' guardado correctamente en tu carpeta de trabajo." << std::endl;
    } else if (sistema == nullptr) {
        std::ofstream reporte("reporte.txt");
        reporte << "=== REPORTE GENERAL DEL SISTEMA DE MATRICULAS ===\n";
        reporte << "Generado por: " << nombre << " (" << id << ")\n";
        reporte << "El sistema central no esta vinculado.\n";
        reporte.close();
        std::cout << "Reporte basico generado en 'reporte.txt'." << std::endl;
    } else {
        std::cout << "Error: no se pudo crear 'reporte.txt'." << std::endl;
    }
}else if (op != 0) {
            std::cout << "Opcion no valida." << std::endl; // Opción inválida en menú principal de Admin
        }
    } while (op != 0); // Sale al elegir 0
}

void Administrador::configurarCiclo(int ciclo, int limiteBase, bool activo) {
    if (sistema != nullptr) sistema->configurarCicloActual(ciclo, activo);
    std::cout << "Ciclo " << ciclo << " configurado | Creditos maximos: " << limiteBase
              << " | Estado: " << (activo ? "Abierto" : "Cerrado") << std::endl; // Muestra configuración aplicada
}

void Administrador::crearCurso(const std::string& codigo, const std::string& nombre, int creditos) {
    std::cout << "Curso configurado: [" << codigo << "] " << nombre << " (" << creditos << " creditos)." << std::endl; // Muestra curso creado
}

bool Administrador::crearTurno(const std::string& codigoCurso, const std::string& turno, const std::string& docenteId,
                               const std::string& dia, int horaInicio, int horaFin, int cupoMaximo) {
    if (horaFin <= horaInicio || cupoMaximo <= 0) {
        std::cout << "Error: horario o cupo invalido." << std::endl; // Valida horas y cupo positivo
        return false;
    }
    std::cout << "Configuracion guardada -> Curso: " << codigoCurso << " | Docente: " << docenteId
              << " | Turno/Seccion: " << turno << " | Horario: " << dia << " " << horaInicio << "-" << horaFin
              << " | Cupo max: " << cupoMaximo << std::endl; // Muestra resumen de asignación
    return true;
}

bool Administrador::editarCupo(const std::string& codigoSeccion, int nuevoCupo) {
    if (nuevoCupo <= 0) {
        return false; // Rechaza cupos no válidos
    }
    std::cout << "Cupo de " << codigoSeccion << " actualizado a " << nuevoCupo << "." << std::endl; // Confirma cambio
    return true;
}

bool Administrador::otorgarSobrecupo(const std::string& estudianteId, int extra, const std::string& resolucion) {
    if (extra <= 0 || resolucion.empty()) {
        std::cout << "Datos de sobrecupo invalidos." << std::endl; // Valida datos mínimos
        return false;
    }
    if (sistema != nullptr && !sistema->convertirASobrecupo(estudianteId, extra, resolucion)) {
        std::cout << "No se encontro el estudiante o no se pudo aplicar el sobrecupo." << std::endl;
        return false;
    }
    std::cout << "Sobrecupo de +" << extra << " creditos asignado a " << estudianteId
              << " (Resolucion: " << resolucion << ")." << std::endl; // Confirma sobrecupo
    return true;
}

void Administrador::agregarDocente(const std::string& idDocente, const std::string& nombreDocente) {
    if (idDocente.empty() || nombreDocente.empty()) {
        std::cout << "El ID y el nombre del docente son obligatorios." << std::endl; // Valida campos vacíos
        return;
    }
    Docente::agregarDocenteCompartido(idDocente, nombreDocente); // Agrega a la lista visible en el rol Docente
    std::cout << "Docente agregado y registrado: [" << idDocente << "] " << nombreDocente << std::endl; // Confirma
}
