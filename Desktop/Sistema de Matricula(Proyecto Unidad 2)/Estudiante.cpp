#include "Estudiante.h"
#include "SistemaMatriculas.h"
#include <iostream>
#include <algorithm>

struct OfertaSeccion {
    std::string codigoSeccion; // Código de la sección (ej. SEC-A)
    int ciclo;                 // Ciclo al que pertenece la oferta
    std::string curso;         // Nombre o código del curso
    int creditos;              // Créditos del curso
    std::string docente;       // Docente asignado
    std::string turno;         // Turno y sección (ej. Manana / Seccion A)
    std::string horario;       // Día y rango horario
    int cupoMaximo;            // Cupo máximo de la sección
    int cupoOcupado;           // Cupos ya ocupados
};

Estudiante::Estudiante(const std::string& id, const std::string& nombre, int cicloActual,
                       int creditosBase, int creditosExtra)
    : Usuario(id, nombre), cicloActual(cicloActual), creditosBase(creditosBase),
      creditosExtra(creditosExtra), matriculaConfirmada(false), seccionesElegidas(), sistema(nullptr) {}

Estudiante::Estudiante(const std::string& id, const std::string& nombre, int cicloActual,
                       int creditosBase, int creditosExtra, SistemaMatriculas* sistema)
    : Usuario(id, nombre), cicloActual(cicloActual), creditosBase(creditosBase),
      creditosExtra(creditosExtra), matriculaConfirmada(false), seccionesElegidas(), sistema(sistema) {}

void Estudiante::mostrarMenu() {
    if (sistema != nullptr) {
        int seleccion = -1;
        do {
            std::vector<Estudiante*> estudiantes;
            for (Usuario* usuario : sistema->getUsuarios()) {
                Estudiante* registrado = dynamic_cast<Estudiante*>(usuario);
                if (registrado != nullptr) estudiantes.push_back(registrado);
            }

            std::cout << "\n=== ESTUDIANTES REGISTRADOS ===\n";
            for (size_t i = 0; i < estudiantes.size(); ++i) {
                std::cout << i + 1 << ". [" << estudiantes[i]->getId() << "] "
                          << estudiantes[i]->getNombre() << " - "
                          << estudiantes[i]->getTipoEstudiante() << "\n";
            }
            std::cout << estudiantes.size() + 1 << ". Registrar estudiante nuevo\n";
            std::cout << "0. Volver al menu principal\nSeleccione: ";
            std::cin >> seleccion;

            Estudiante* alumno = nullptr;
            if (seleccion >= 1 && seleccion <= static_cast<int>(estudiantes.size())) {
                alumno = estudiantes[seleccion - 1];
            } else if (seleccion == static_cast<int>(estudiantes.size()) + 1) {
                std::string nuevoNombre;
                std::cin.ignore();
                std::cout << "Nombre completo: ";
                std::getline(std::cin, nuevoNombre);
                alumno = sistema->registrarEstudianteRegular(nuevoNombre);
                if (alumno != nullptr) {
                    std::cout << "Registrado: [" << alumno->getId() << "] "
                              << alumno->getNombre() << "\n";
                } else {
                    std::cout << "El nombre es obligatorio.\n";
                }
            } else if (seleccion != 0) {
                std::cout << "Seleccion no valida.\n";
            }
            if (alumno == nullptr) continue;

            bool enPortal = true;
            while (enPortal) {
                const Matricula* matricula = sistema->buscarMatricula(alumno->getId());
                int creditosUsados = 0;
                if (matricula != nullptr) {
                    for (const std::string& codigo : matricula->getCodigosSeccion()) {
                        SeccionTurno* seccion = sistema->buscarSeccion(codigo);
                        Curso* curso = seccion == nullptr ? nullptr : sistema->buscarCurso(seccion->getCodigoCurso());
                        if (curso != nullptr) creditosUsados += curso->getCreditos();
                    }
                }
                bool confirmada = matricula != nullptr && matricula->estaConfirmada();
                std::cout << "\n--- MATRICULA: [" << alumno->getId() << "] "
                          << alumno->getNombre() << " ---\n"
                          << "Tipo: " << alumno->getTipoEstudiante()
                          << " | Creditos: " << creditosUsados << "/"
                          << alumno->getLimiteCreditos()
                          << " | Estado: " << (confirmada ? "CONFIRMADA" : "PENDIENTE") << "\n";

                const std::vector<SeccionTurno*>& secciones = sistema->getSecciones();
                for (size_t i = 0; i < secciones.size(); ++i) {
                    SeccionTurno* seccion = secciones[i];
                    Curso* curso = sistema->buscarCurso(seccion->getCodigoCurso());
                    std::string nombreCurso = curso == nullptr ? "Curso desconocido" : curso->getNombre();
                    bool elegida = matricula != nullptr &&
                        std::find(matricula->getCodigosSeccion().begin(),
                                  matricula->getCodigosSeccion().end(),
                                  seccion->getCodigoSeccion()) != matricula->getCodigosSeccion().end();
                    std::cout << i + 1 << ". [" << seccion->getCodigoSeccion() << "] "
                              << nombreCurso << " | Docente " << seccion->getDocenteId()
                              << " | " << seccion->getTurno() << " | " << seccion->getDia()
                              << " " << seccion->getHoraInicio() << "-" << seccion->getHoraFin()
                              << " | Cupos " << seccion->getInscritos() << "/"
                              << seccion->getCupoMaximo() << (elegida ? " [ELEGIDA]" : "") << "\n";
                }

                std::cout << "1. Agregar seccion\n2. Quitar seccion\n"
                          << "3. Confirmar matricula\n0. Volver a estudiantes\nOpcion: ";
                int opcion;
                std::cin >> opcion;
                if (opcion == 0) {
                    enPortal = false;
                } else if (opcion == 1 || opcion == 2) {
                    if (confirmada) {
                        std::cout << "La matricula esta confirmada y no admite cambios.\n";
                        continue;
                    }
                    int indice;
                    std::cout << "Seleccione el numero de seccion: ";
                    std::cin >> indice;
                    if (indice < 1 || indice > static_cast<int>(secciones.size())) {
                        std::cout << "Seleccion no valida.\n";
                        continue;
                    }
                    const std::string codigo = secciones[indice - 1]->getCodigoSeccion();
                    bool resultado = opcion == 1
                        ? sistema->registrarSeccionEnMatricula(alumno->getId(), codigo)
                        : sistema->quitarSeccionDeMatricula(alumno->getId(), codigo);
                    std::cout << (resultado ? "Operacion realizada.\n"
                                            : "No se pudo completar. Verifique ciclo, cupos, creditos y estado.\n");
                } else if (opcion == 3) {
                    if (!sistema->confirmarMatricula(alumno->getId())) {
                        std::cout << "No se pudo confirmar: agregue al menos una seccion.\n";
                    } else {
                        std::cout << "Matricula confirmada.\n";
                    }
                } else {
                    std::cout << "Opcion no valida.\n";
                }
            }
        } while (seleccion != 0);
        return;
    }

    // Lista inicial de estudiantes registrados (incluye al estudiante actual)
    std::vector<std::string> estudiantesRegistrados = {
        id + " - " + nombre + " (Ciclo " + std::to_string(cicloActual) + ")",
        "EST-02 - Luis Ramirez (Ciclo 1)",
        "EST-03 - Sofia Vega (Ciclo 1)"
    };

    // Catálogo de ciclos disponibles con curso, docente, turno/sección y cupo máximo
    std::vector<OfertaSeccion> oferta = {
        {"SEC-01", 1, "Programacion Avanzada", 4, "Docente Asignado 1", "Manana / Seccion A", "Lun 08:00-10:00", 30, 12},
        {"SEC-02", 1, "Matematica Discreta",   4, "Docente Asignado 2", "Tarde / Seccion B",  "Mie 14:00-16:00", 25, 10},
        {"SEC-03", 2, "Base de Datos",         4, "Docente Asignado 1", "Manana / Seccion A", "Jue 10:00-12:00", 28, 20}
    };

    int opLista = -1; // Opción para escoger estudiante o registrar uno nuevo
    do {
        std::cout << "\n=== ROL ESTUDIANTE ===" << std::endl; // Cabecera del rol estudiante
        std::cout << "Lista de estudiantes registrados:" << std::endl; // Muestra estudiantes existentes
        for (size_t i = 0; i < estudiantesRegistrados.size(); ++i) {
            std::cout << (i + 1) << ". " << estudiantesRegistrados[i] << std::endl; // Lista numerada
        }
        std::cout << (estudiantesRegistrados.size() + 1) << ". Registrarse como nuevo estudiante" << std::endl; // Opción de registro
        std::cout << "0. Volver al menu principal" << std::endl; // Regresa al menú inicial
        std::cout << "Seleccione una opcion: ";
        std::cin >> opLista; // Lee elección

        std::string alumnoActivo = estudiantesRegistrados[0]; // Estudiante con el que se operará
        bool entraAlPortal = false; // Controla si entra al portal de matrícula

        if (opLista >= 1 && opLista <= static_cast<int>(estudiantesRegistrados.size())) {
            alumnoActivo = estudiantesRegistrados[opLista - 1]; // Toma el estudiante seleccionado
            entraAlPortal = true;
        } else if (opLista == static_cast<int>(estudiantesRegistrados.size()) + 1) {
            std::string nuevoNombre; // Datos del nuevo estudiante
            int nuevoCiclo; // Ciclo del nuevo estudiante
            std::cin.ignore(); // Limpia salto de línea pendiente
            std::cout << "\n--- Registro de Nuevo Estudiante ---" << std::endl;
            std::cout << "Nombre completo: ";
            std::getline(std::cin, nuevoNombre); // Lee nombre
            std::cout << "Ciclo actual: ";
            std::cin >> nuevoCiclo; // Lee ciclo

            if (!nuevoNombre.empty()) {
                int numero = static_cast<int>(estudiantesRegistrados.size()) + 1;
                std::string nuevoId = "EST-" + std::string(numero < 10 ? "0" : "") + std::to_string(numero);
                this->id = nuevoId; // Actualiza ID del objeto actual
                this->nombre = nuevoNombre; // Actualiza nombre del objeto actual
                this->cicloActual = (nuevoCiclo > 0) ? nuevoCiclo : 1; // Asigna ciclo válido
                this->matriculaConfirmada = false; // Reinicia estado de matrícula
                this->seccionesElegidas.clear(); // Limpia elecciones previas

                alumnoActivo = this->id + " - " + this->nombre + " (Ciclo " + std::to_string(this->cicloActual) + ")";
                estudiantesRegistrados.push_back(alumnoActivo); // Agrega el nuevo estudiante a la lista
                std::cout << "Registro completado exitosamente." << std::endl;
                entraAlPortal = true;
            } else {
                std::cout << "Error: ID y nombre son obligatorios." << std::endl; // Evita registro vacío
            }
        } else if (opLista != 0) {
            std::cout << "Opcion no valida." << std::endl; // Opción fuera de rango
        }

        while (entraAlPortal) {
            int creditosUsados = 0; // Suma créditos de secciones elegidas
            for (const std::string& cod : seccionesElegidas) {
                for (const auto& sec : oferta) {
                    if (sec.codigoSeccion == cod) {
                        creditosUsados += sec.creditos; // Acumula créditos seleccionados
                    }
                }
            }
            int creditosDisponibles = getLimiteCreditos() - creditosUsados; // Créditos restantes disponibles

            std::cout << "\n--- PORTAL DE MATRICULA: " << alumnoActivo << " ---" << std::endl; // Datos del alumno
            std::cout << "Tipo: " << getTipoEstudiante()
                      << " | Limite creditos: " << getLimiteCreditos()
                      << " | Usados: " << creditosUsados
                      << " | Disponibles: " << creditosDisponibles
                      << " | Estado: " << (matriculaConfirmada ? "CONFIRMADA" : "PENDIENTE") << std::endl; // Muestra créditos y estado

            std::cout << "\nCiclos y secciones disponibles:" << std::endl; // Lista ciclos, cursos, docente, turno/sección y cupo máx
            for (const auto& sec : oferta) {
                bool yaElegida = std::find(seccionesElegidas.begin(), seccionesElegidas.end(), sec.codigoSeccion) != seccionesElegidas.end();
                std::cout << "  [" << sec.codigoSeccion << "] Ciclo " << sec.ciclo
                          << " | Curso: " << sec.curso << " (" << sec.creditos << " cr.)"
                          << " | Docente: " << sec.docente
                          << " | Turno/Seccion: " << sec.turno
                          << " | Horario: " << sec.horario
                          << " | Cupos: " << sec.cupoOcupado << "/" << sec.cupoMaximo
                          << (yaElegida ? " [ELEGIDA]" : "") << std::endl; // Detalle completo de cada opción
            }

            std::cout << "\n1. Escoger seccion para matricular" << std::endl; // Selecciona una sección disponible
            std::cout << "2. Quitar seccion elegida" << std::endl; // Quita una sección si aún no confirmó
            std::cout << "3. Confirmar matricula" << std::endl; // Confirma la matrícula
            std::cout << "0. Volver a la lista de estudiantes" << std::endl; // Sale del portal del alumno
            std::cout << "Opcion: ";

            int opPortal = -1; // Opción dentro del portal del estudiante
            std::cin >> opPortal; // Lee elección

            if (opPortal == 1) {
                if (matriculaConfirmada) {
                    std::cout << "Tu matricula ya esta confirmada y no admite cambios." << std::endl; // Bloquea tras confirmar
                    continue;
                }
                std::string codigoBuscado; // Código de sección a elegir
                std::cin.ignore(); // Limpia salto de línea
                std::cout << "Ingrese el codigo de seccion a escoger (ej. SEC-01): ";
                std::getline(std::cin, codigoBuscado); // Lee código

                bool encontrada = false; // Indica si existe la sección
                for (auto& sec : oferta) {
                    if (sec.codigoSeccion == codigoBuscado) {
                        encontrada = true;
                        bool yaEsta = std::find(seccionesElegidas.begin(), seccionesElegidas.end(), codigoBuscado) != seccionesElegidas.end();
                        if (yaEsta) {
                            std::cout << "Ya escogiste esta seccion." << std::endl; // Evita duplicados
                        } else if (sec.cupoOcupado >= sec.cupoMaximo) {
                            std::cout << "La seccion no tiene cupos disponibles." << std::endl; // Valida cupo máximo
                        } else if (sec.creditos > creditosDisponibles) {
                            std::cout << "No tienes creditos suficientes para este curso." << std::endl; // Valida créditos
                        } else {
                            seccionesElegidas.push_back(codigoBuscado); // Registra elección
                            sec.cupoOcupado++; // Ocupa un cupo de la sección
                            std::cout << "Seccion " << codigoBuscado << " agregada a tu seleccion." << std::endl; // Confirma elección
                        }
                        break;
                    }
                }
                if (!encontrada) {
                    std::cout << "Codigo de seccion no encontrado." << std::endl; // Aviso si no existe
                }
            } else if (opPortal == 2) {
                if (matriculaConfirmada) {
                    std::cout << "No puedes quitar secciones porque la matricula ya fue confirmada." << std::endl; // Bloquea si confirmó
                    continue;
                }
                std::string codigoQuitar; // Código a quitar
                std::cin.ignore(); // Limpia salto de línea
                std::cout << "Ingrese el codigo de seccion a quitar: ";
                std::getline(std::cin, codigoQuitar); // Lee código

                auto it = std::find(seccionesElegidas.begin(), seccionesElegidas.end(), codigoQuitar);
                if (it != seccionesElegidas.end()) {
                    seccionesElegidas.erase(it); // Quita sección de la lista elegida
                    for (auto& sec : oferta) {
                        if (sec.codigoSeccion == codigoQuitar && sec.cupoOcupado > 0) {
                            sec.cupoOcupado--; // Libera el cupo ocupado
                            break;
                        }
                    }
                    std::cout << "Seccion quitada de tu seleccion." << std::endl; // Confirma eliminación
                } else {
                    std::cout << "No tenias esa seccion elegida." << std::endl; // Aviso si no estaba
                }
            } else if (opPortal == 3) {
                if (seccionesElegidas.empty()) {
                    std::cout << "Debes escoger al menos una seccion antes de confirmar tu matricula." << std::endl; // Exige al menos 1 sección
                } else {
                    confirmarMatricula(); // Marca matrícula como confirmada
                }
            } else if (opPortal == 0) {
                entraAlPortal = false; // Vuelve a la lista de estudiantes
            } else {
                std::cout << "Opcion no valida." << std::endl; // Entrada inválida
            }
        }
    } while (opLista != 0); // Sale al menú principal cuando elige 0
}

int Estudiante::getLimiteCreditos() const {
    return creditosBase + creditosExtra; // Calcula el total de créditos permitidos
}

int Estudiante::getCicloActual() const { return cicloActual; }
int Estudiante::getCreditosBase() const { return creditosBase; }
void Estudiante::setSistema(SistemaMatriculas* sistemaActual) { sistema = sistemaActual; }

bool Estudiante::estaConfirmada() const {
    return matriculaConfirmada; // Devuelve si ya confirmó
}

void Estudiante::confirmarMatricula() {
    if (matriculaConfirmada) {
        std::cout << "La matricula ya se encontraba confirmada." << std::endl; // Evita reconfirmar
        return;
    }
    matriculaConfirmada = true; // Confirma la matrícula
    std::cout << "Matricula confirmada exitosamente con " << seccionesElegidas.size() << " seccion(es)." << std::endl; // Confirma por consola
}

bool Estudiante::operator==(const Estudiante& otro) const {
    return this->id == otro.id; // Dos estudiantes son iguales si tienen el mismo ID
}
