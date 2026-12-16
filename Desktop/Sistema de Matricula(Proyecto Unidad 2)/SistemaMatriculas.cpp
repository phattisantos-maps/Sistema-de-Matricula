#include "SistemaMatriculas.h"
#include "Administrador.h"
#include "Docente.h"
#include <fstream>   // Para lectura y escritura de archivos (ifstream, ofstream)
#include <iostream>

SistemaMatriculas::SistemaMatriculas()
    : cicloHabilitado(1), cicloAbierto(false) {} // Inicia en ciclo 1 y cerrado hasta que Admin lo abra

SistemaMatriculas::~SistemaMatriculas() {
    for (Usuario* u : usuarios) {
        delete u; // Libera cada objeto Usuario reservado con new
    }
    for (SeccionTurno* s : secciones) {
        delete s; // Libera cada objeto SeccionTurno reservado con new
    }
}

Curso* SistemaMatriculas::buscarCurso(const std::string& codigoCurso) {
    for (size_t i = 0; i < cursos.size(); ++i) {
        if (cursos[i].getCodigo() == codigoCurso) {
            return &cursos[i]; // Devuelve la dirección del curso encontrado
        }
    }
    return nullptr; // Retorna nulo si no existe
}

SeccionTurno* SistemaMatriculas::buscarSeccion(const std::string& codigoSeccion) {
    for (SeccionTurno* s : secciones) {
        if (s->getCodigoSeccion() == codigoSeccion) {
            return s; // Devuelve el puntero a la sección encontrada
        }
    }
    return nullptr; // Retorna nulo si no existe
}

Estudiante* SistemaMatriculas::buscarEstudiante(const std::string& estudianteId) {
    for (Usuario* u : usuarios) {
        if (u->getId() == estudianteId) {
            return dynamic_cast<Estudiante*>(u); // Devuelve Estudiante* solo si el usuario es estudiante
        }
    }
    return nullptr;
}

void SistemaMatriculas::agregarUsuario(Usuario* u) {
    if (u != nullptr) {
        usuarios.push_back(u); // Agrega el puntero al vector general
    }
}

EstudianteRegular* SistemaMatriculas::registrarEstudianteRegular(const std::string& nombre) {
    if (nombre.empty()) return nullptr;
    int contador = 1;
    for (Usuario* u : usuarios) {
        if (dynamic_cast<Estudiante*>(u) != nullptr) contador++; // Cuenta estudiantes actuales para el ID
    }
    std::string id = "EST-" + std::string(contador < 10 ? "0" : "") + std::to_string(contador);
    EstudianteRegular* nuevo = new EstudianteRegular(id, nombre, cicloHabilitado, 22, 0);
    nuevo->setSistema(this);
    usuarios.push_back(nuevo); // Lo registra en el sistema
    return nuevo;
}

bool SistemaMatriculas::convertirASobrecupo(const std::string& estudianteId, int extra, const std::string& resolucion) {
    if (extra <= 0 || resolucion.empty()) return false;
    for (size_t i = 0; i < usuarios.size(); ++i) {
        Estudiante* est = dynamic_cast<Estudiante*>(usuarios[i]);
        if (est != nullptr && est->getId() == estudianteId) {
            EstudianteSobrecupo* conSobrecupo = new EstudianteSobrecupo(
                est->getId(), est->getNombre(), est->getCicloActual(),
                est->getCreditosBase(), extra, resolucion
            );
            conSobrecupo->setSistema(this);
            delete usuarios[i];           // Libera el objeto EstudianteRegular anterior
            usuarios[i] = conSobrecupo;   // Reemplaza el puntero en la misma posición
            return true;
        }
    }
    return false; // No se encontró el estudiante
}
bool SistemaMatriculas::guardarDatos() const {
    std::ofstream archivo("datos_sistema.txt"); // Abre archivo de salida para guardar estado
    if (!archivo.is_open()) {
        return false; // Retorna false si no pudo abrir el archivo
    }
    archivo << "CICLO " << cicloHabilitado << " " << (cicloAbierto ? 1 : 0) << "\n"; // Guarda configuración de ciclo
    archivo << "CURSOS " << cursos.size() << "\n"; // Guarda cantidad de cursos
    for (const Curso& c : cursos) {
        archivo << c.getCodigo() << "|" << c.getNombre() << "|" << c.getCreditos() << "\n"; // Guarda cada curso
    }
    archivo.close(); // Cierra el archivo de forma limpia
    return true;
}

bool SistemaMatriculas::cargarDatos() {
    std::ifstream archivo("datos_sistema.txt"); // Intenta abrir archivo guardado
    if (!archivo.is_open()) {
        return false; // Si aún no existe archivo, no falla el arranque
    }
    std::string etiqueta;
    if (archivo >> etiqueta >> cicloHabilitado >> cicloAbierto) {
        archivo.close(); // Cierra tras leer ciclo
        return true;
    }
    archivo.close();
    return false;
}

bool SistemaMatriculas::exportarReporteTxt(const std::string& ruta) const {
    std::string nombreArchivo = ruta.empty() ? "reporte_matriculas.txt" : ruta; // Usa nombre por defecto si está vacío
    std::ofstream reporte(nombreArchivo); // Abre o crea el archivo de reporte
    if (!reporte.is_open()) {
        return false; // Retorna false si no pudo abrir el archivo
    }

    int administradores = 0, docentes = 0, estudiantes = 0, sobrecupos = 0;
    for (Usuario* u : usuarios) {
        if (dynamic_cast<Administrador*>(u) != nullptr) administradores++;
        if (dynamic_cast<Docente*>(u) != nullptr) docentes++;
        Estudiante* est = dynamic_cast<Estudiante*>(u);
        if (est != nullptr) {
            estudiantes++;
            if (dynamic_cast<EstudianteSobrecupo*>(est) != nullptr) sobrecupos++;
        }
    }
    int confirmadas = 0;
    for (const Matricula& m : matriculas) {
        if (m.estaConfirmada()) confirmadas++;
    }

    reporte << "=== REPORTE GENERAL DEL SISTEMA DE MATRICULAS ===\n";
    reporte << "Ciclo activo: " << cicloHabilitado << "\n";
    reporte << "Estado del ciclo: " << (cicloAbierto ? "Abierto" : "Cerrado") << "\n";
    reporte << "Usuarios registrados: " << usuarios.size() << "\n";
    reporte << "Administradores: " << administradores << "\n";
    reporte << "Docentes: " << docentes << "\n";
    reporte << "Estudiantes: " << estudiantes << "\n";
    reporte << "Estudiantes con sobrecupo: " << sobrecupos << "\n";
    reporte << "Cursos registrados: " << cursos.size() << "\n";
    reporte << "Secciones registradas: " << secciones.size() << "\n";
    reporte << "Matriculas registradas: " << matriculas.size() << "\n";
    reporte << "Matriculas confirmadas: " << confirmadas << "\n";
    reporte << "Matriculas pendientes: " << (matriculas.size() - confirmadas) << "\n";
    reporte << "\n=== CURSOS ===\n";
    for (const Curso& c : cursos) {
        reporte << "[" << c.getCodigo() << "] " << c.getNombre()
                << " - " << c.getCreditos() << " creditos\n";
    }
    reporte << "\n=== SECCIONES ===\n";
    for (SeccionTurno* s : secciones) {
        reporte << "[" << s->getCodigoSeccion() << "] Curso " << s->getCodigoCurso()
                << " | Docente " << s->getDocenteId()
                << " | " << s->getTurno()
                << " | " << s->getDia() << " " << s->getHoraInicio() << "-" << s->getHoraFin()
                << " | Cupos " << s->getInscritos() << "/" << s->getCupoMaximo() << "\n";
    }
    reporte << "\n=== MATRICULAS ===\n";
    for (const Matricula& m : matriculas) {
        m.imprimir(reporte);
    }

    reporte.close(); // Cierra el archivo
    return true;
}

void SistemaMatriculas::configurarCicloActual(int ciclo, bool abierto) {
    cicloHabilitado = ciclo;
    cicloAbierto = abierto;
}

std::string SistemaMatriculas::registrarDocente(const std::string& nombre) {
    if (nombre.empty()) return "";
    int numero = 1;
    for (Usuario* u : usuarios) {
        if (dynamic_cast<Docente*>(u) != nullptr) numero++;
    }
    std::string id = "DOC-" + std::string(numero < 10 ? "0" : "") + std::to_string(numero);
    Docente* docente = new Docente(id, nombre, this);
    usuarios.push_back(docente);
    Docente::agregarDocenteCompartido(id, nombre);
    return id;
}

std::string SistemaMatriculas::crearCurso(const std::string& nombre, int creditos) {
    if (nombre.empty() || creditos <= 0) return "";
    int numero = static_cast<int>(cursos.size()) + 1;
    std::string codigo = "CUR-" + std::string(numero < 10 ? "0" : "") + std::to_string(numero);
    cursos.push_back(Curso(codigo, nombre, creditos));
    return codigo;
}

std::string SistemaMatriculas::crearSeccion(const std::string& codigoCurso, const std::string& turno,
                                             const std::string& docenteId, const std::string& dia,
                                             int horaInicio, int horaFin, int cupoMaximo) {
    Curso* curso = buscarCurso(codigoCurso);
    bool docenteRegistrado = false;
    for (Usuario* usuario : usuarios) {
        Docente* docente = dynamic_cast<Docente*>(usuario);
        if (docente != nullptr && docente->getId() == docenteId) {
            docenteRegistrado = true;
            break;
        }
    }
    if (curso == nullptr || !docenteRegistrado || horaFin <= horaInicio || cupoMaximo <= 0) return "";
    int numero = static_cast<int>(secciones.size()) + 1;
    std::string codigo = "SEC-" + std::string(numero < 10 ? "0" : "") + std::to_string(numero);
    secciones.push_back(new SeccionTurno(codigo, turno, docenteId, dia,
                                         horaInicio, horaFin, cupoMaximo, *curso));
    return codigo;
}

void SistemaMatriculas::inicializarDatosPredeterminados() {
    if (!usuarios.empty() || !cursos.empty()) return;

    configurarCicloActual(1, true);
    agregarUsuario(new Administrador("ADM-01", "Administrador Principal"));
    usuarios.push_back(new Docente("DOC-01", "Maria Lopez"));
    usuarios.push_back(new Docente("DOC-02", "Carlos Perez"));
    Docente::agregarDocenteCompartido("DOC-01", "Maria Lopez");
    Docente::agregarDocenteCompartido("DOC-02", "Carlos Perez");

    EstudianteRegular* estudiante1 = new EstudianteRegular("EST-01", "Ana Torres", 1, 22, 0);
    EstudianteRegular* estudiante2 = new EstudianteRegular("EST-02", "Luis Ramirez", 1, 22, 0);
    EstudianteSobrecupo* estudiante3 = new EstudianteSobrecupo("EST-03", "Sofia Vega", 1, 22, 4, "RES-2026-01");
    estudiante1->setSistema(this);
    estudiante2->setSistema(this);
    estudiante3->setSistema(this);
    usuarios.push_back(estudiante1);
    usuarios.push_back(estudiante2);
    usuarios.push_back(estudiante3);

    cursos.push_back(Curso("CUR-01", "Programacion Avanzada", 4));
    cursos.push_back(Curso("CUR-02", "Matematica Discreta", 4));
    cursos.push_back(Curso("CUR-03", "Base de Datos", 4));

    secciones.push_back(new SeccionTurno("SEC-01", "Manana [A]", "DOC-01", "Lunes", 8, 10, 30, cursos[0]));
    secciones.push_back(new SeccionTurno("SEC-02", "Tarde [B]", "DOC-02", "Miercoles", 14, 16, 25, cursos[1]));
    secciones.push_back(new SeccionTurno("SEC-03", "Noche [C]", "DOC-01", "Jueves", 18, 20, 28, cursos[2]));
    secciones[0]->registrarAlumno();
    secciones[1]->registrarAlumno();

    Matricula m1("MAT-01", "EST-01", 1);
    m1.agregarSeccion("SEC-01");
    m1.confirmar();
    matriculas.push_back(m1);
    Matricula m2("MAT-02", "EST-03", 1);
    m2.agregarSeccion("SEC-02");
    matriculas.push_back(m2);
}

const std::vector<Usuario*>& SistemaMatriculas::getUsuarios() const { return usuarios; }
const std::vector<Curso>& SistemaMatriculas::getCursos() const { return cursos; }
const std::vector<SeccionTurno*>& SistemaMatriculas::getSecciones() const { return secciones; }
const std::vector<Matricula>& SistemaMatriculas::getMatriculas() const { return matriculas; }
void SistemaMatriculas::agregarMatricula(const Matricula& matricula) { matriculas.push_back(matricula); }
int SistemaMatriculas::getCicloHabilitado() const { return cicloHabilitado; }
bool SistemaMatriculas::estaCicloAbierto() const { return cicloAbierto; }

const Matricula* SistemaMatriculas::buscarMatricula(const std::string& estudianteId) const {
    for (const Matricula& matricula : matriculas) {
        if (matricula.getEstudianteId() == estudianteId) return &matricula;
    }
    return nullptr;
}

bool SistemaMatriculas::registrarSeccionEnMatricula(const std::string& estudianteId,
                                                     const std::string& codigoSeccion) {
    if (!puedeMatricularSeccion(estudianteId, codigoSeccion)) return false;
    SeccionTurno* seccion = buscarSeccion(codigoSeccion);
    if (seccion == nullptr) return false;

    Matricula* matricula = nullptr;
    for (Matricula& actual : matriculas) {
        if (actual.getEstudianteId() == estudianteId) {
            matricula = &actual;
            break;
        }
    }
    if (matricula != nullptr && matricula->estaConfirmada()) return false;

    if (matricula == nullptr) {
        int numero = static_cast<int>(matriculas.size()) + 1;
        std::string codigo = "MAT-" + std::string(numero < 10 ? "0" : "") + std::to_string(numero);
        matriculas.push_back(Matricula(codigo, estudianteId, cicloHabilitado));
        matricula = &matriculas.back();
    }
    if (!matricula->agregarSeccion(codigoSeccion)) return false;
    if (!seccion->registrarAlumno()) {
        matricula->quitarSeccion(codigoSeccion);
        return false;
    }
    return true;
}

bool SistemaMatriculas::puedeMatricularSeccion(const std::string& estudianteId,
                                                const std::string& codigoSeccion) {
    if (!cicloAbierto) return false;
    Estudiante* estudiante = nullptr;
    for (Usuario* usuario : usuarios) {
        Estudiante* candidato = dynamic_cast<Estudiante*>(usuario);
        if (candidato != nullptr && candidato->getId() == estudianteId) {
            estudiante = candidato;
            break;
        }
    }
    SeccionTurno* seccion = nullptr;
    for (SeccionTurno* candidato : secciones) {
        if (candidato->getCodigoSeccion() == codigoSeccion) {
            seccion = candidato;
            break;
        }
    }
    if (estudiante == nullptr || seccion == nullptr || !seccion->tieneCupo()) return false;
    Curso* curso = buscarCurso(seccion->getCodigoCurso());
    if (curso == nullptr) return false;

    const Matricula* matricula = buscarMatricula(estudianteId);
    if (matricula == nullptr) return curso->getCreditos() <= estudiante->getLimiteCreditos();
    if (matricula->estaConfirmada()) return false;

    int creditosUsados = 0;
    for (const std::string& codigo : matricula->getCodigosSeccion()) {
        SeccionTurno* elegida = buscarSeccion(codigo);
        Curso* cursoElegido = elegida == nullptr ? nullptr : buscarCurso(elegida->getCodigoCurso());
        if (cursoElegido != nullptr) creditosUsados += cursoElegido->getCreditos();
    }
    return curso->getCreditos() <= estudiante->getLimiteCreditos() - creditosUsados;
}

bool SistemaMatriculas::quitarSeccionDeMatricula(const std::string& estudianteId,
                                                  const std::string& codigoSeccion) {
    for (Matricula& matricula : matriculas) {
        if (matricula.getEstudianteId() == estudianteId && matricula.quitarSeccion(codigoSeccion)) {
            SeccionTurno* seccion = buscarSeccion(codigoSeccion);
            if (seccion != nullptr) seccion->liberarAlumno();
            return true;
        }
    }
    return false;
}

bool SistemaMatriculas::confirmarMatricula(const std::string& estudianteId) {
    for (Matricula& matricula : matriculas) {
        if (matricula.getEstudianteId() == estudianteId) return matricula.confirmar();
    }
    return false;
}


