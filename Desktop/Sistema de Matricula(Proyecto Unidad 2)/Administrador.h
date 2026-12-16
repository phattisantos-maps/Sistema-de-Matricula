#ifndef ADMINISTRADOR_H // Evita inclusión múltiple de esta cabecera
#define ADMINISTRADOR_H

#include "Usuario.h" // Hereda de Usuario
#include <string>

class SistemaMatriculas;

class Administrador : public Usuario {
private:
    SistemaMatriculas* sistema;
public:
    Administrador(const std::string& id, const std::string& nombre); // Constructor del administrador
    Administrador(const std::string& id, const std::string& nombre, SistemaMatriculas* sistema);
    void mostrarMenu() override; // Muestra el menú de opciones del administrador

    void agregarDocente(const std::string& idDocente, const std::string& nombreDocente); // Registra un docente por consola
    void configurarCiclo(int ciclo, int limiteBase, bool activo); // Configura ciclo, límite de créditos base y estado
    void crearCurso(const std::string& codigo, const std::string& nombre, int creditos); // Crea un curso nuevo
    bool crearTurno(const std::string& codigoCurso, const std::string& turno, const std::string& docenteId,
                    const std::string& dia, int horaInicio, int horaFin, int cupoMaximo); // Crea una sección/turno
    bool editarCupo(const std::string& codigoSeccion, int nuevoCupo); // Actualiza el cupo máximo de una sección
    bool otorgarSobrecupo(const std::string& estudianteId, int extra, const std::string& resolucion); // Asigna sobrecupo con resolución
};

#endif
