#ifndef ESTUDIANTE_H // Evita inclusión múltiple de esta cabecera
#define ESTUDIANTE_H

#include "Usuario.h" // Hereda de Usuario
#include <string>
#include <vector>

class SistemaMatriculas;

class Estudiante : public Usuario {
protected:
    int cicloActual;                 // Ciclo académico del estudiante
    int creditosBase;                // Créditos permitidos por defecto
    int creditosExtra;               // Créditos adicionales por sobrecupo
    bool matriculaConfirmada;        // Indica si ya confirmó su matrícula
    std::vector<std::string> seccionesElegidas; // Códigos de sección escogidos por el estudiante
    SistemaMatriculas* sistema;

public:
    // Constructor: inicializa datos de Usuario y los atributos del estudiante
    Estudiante(const std::string& id, const std::string& nombre, int cicloActual,
               int creditosBase, int creditosExtra);
    Estudiante(const std::string& id, const std::string& nombre, int cicloActual,
               int creditosBase, int creditosExtra, SistemaMatriculas* sistema);
    virtual ~Estudiante() = default; // Destructor virtual seguro para jerarquías

    void mostrarMenu() override;             // Menú completo de estudiante en consola
    int getLimiteCreditos() const;           // Retorna creditosBase + creditosExtra
    int getCicloActual() const;
    int getCreditosBase() const;
    virtual std::string getTipoEstudiante() const = 0; // Tipo de estudiante (Regular / Sobrecupo)
    bool estaConfirmada() const;             // Indica si la matrícula está confirmada
    void confirmarMatricula();               // Confirma la matrícula si hay secciones elegidas
    void setSistema(SistemaMatriculas* sistema);

    bool operator==(const Estudiante& otro) const; // Compara estudiantes por su ID
};

#endif
