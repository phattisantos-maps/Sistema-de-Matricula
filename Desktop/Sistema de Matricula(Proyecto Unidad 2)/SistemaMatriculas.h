#ifndef SISTEMA_MATRICULAS_H // Evita doble inclusión del archivo de cabecera
#define SISTEMA_MATRICULAS_H

#include <vector>
#include <string>
#include "Usuario.h"
#include "Estudiante.h"
#include "Estudianteregular.h"
#include "EstudianteSobrecupo.h"
#include "Curso.h"
#include "SeccionTurno.h"
// #include "Matricula.h" // <-- Descomentar cuando tu compañero suba Matricula.h

class SistemaMatriculas {
private:
    int cicloHabilitado;                     // Guarda el número de ciclo lectivo activo (ej. 1, 2, 3)
    bool cicloAbierto;                       // Indica si los estudiantes pueden matricularse o no
    std::vector<Usuario*> usuarios;          // Lista polimórfica de Admin, Docentes y Estudiantes
    std::vector<Curso> cursos;               // Catálogo de cursos creados
    std::vector<SeccionTurno*> secciones;    // Lista de secciones/turnos creados en memoria dinámica
    // std::vector<Matricula> matriculas;    // <-- Descomentar cuando esté Matricula.h

public:
    SistemaMatriculas();                     // Inicializa valores por defecto del sistema
    ~SistemaMatriculas();                    // Libera la memoria dinámica de usuarios y secciones

    // Búsquedas
    Curso* buscarCurso(const std::string& codigoCurso);             // Busca un curso por código y devuelve su puntero
    SeccionTurno* buscarSeccion(const std::string& codigoSeccion);  // Busca una sección por código y devuelve su puntero
    Estudiante* buscarEstudiante(const std::string& estudianteId);  // Busca un estudiante por ID usando dynamic_cast

    // Gestión de usuarios y cursos
    void agregarUsuario(Usuario* u);                                                 // Añade un usuario (Admin, Docente o Estudiante)
    EstudianteRegular* registrarEstudianteRegular(const std::string& nombre, int ciclo); // Crea y registra un alumno regular
    bool convertirASobrecupo(const std::string& estudianteId, int extra, const std::string& resolucion); // Reemplaza Regular por Sobrecupo

    // Persistencia y reportes
    bool guardarDatos() const;               // Guarda usuarios, cursos y secciones en archivos de texto
    bool cargarDatos();                      // Carga los datos guardados al iniciar el programa
    bool exportarReporteTxt(const std::string& ruta) const; // Genera un reporte legible en .txt
};

#endif
