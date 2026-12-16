#ifndef ADMINISTRADOR_H // Evita inclusión múltiple
#define ADMINISTRADOR_H

#include "Usuario.h" // Hereda de Usuario
#include <string>

class Administrador : public Usuario {
public:
    Administrador(const std::string& id, const std::string& nombre); // Constructor del administrador
    void mostrarMenu() override; // Despliega el menú de administración en consola

    void configurarCiclo(int ciclo, int limiteBase, bool activo); // Configura ciclo lectivo, límite de créditos y estado
    void crearCurso(const std::string& codigo, const std::string& nombre, int creditos); // Registra un nuevo curso
    bool crearTurno(const std::string& codigoCurso, const std::string& turno, const std::string& docenteId,
                    const std::string& dia, int horaInicio, int horaFin, int cupoMaximo); // Crea una sección/turno
    bool editarCupo(const std::string& codigoSeccion, int nuevoCupo); // Modifica el cupo máximo de una sección
    bool otorgarSobrecupo(const std::string& estudianteId, int extra, const std::string& resolucion); // Asigna créditos extra con resolución
};

#endif
