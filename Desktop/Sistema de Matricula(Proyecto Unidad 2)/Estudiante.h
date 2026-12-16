#ifndef ESTUDIANTE_H // Evita inclusión múltiple de esta cabecera
#define ESTUDIANTE_H

#include "Usuario.h" // Hereda de Usuario
#include <string>

class Estudiante : public Usuario {
protected:
    int cicloActual;          // Ciclo académico del estudiante
    int creditosBase;         // Créditos permitidos por defecto
    int creditosExtra;        // Créditos adicionales (0 si es regular, >0 si tiene sobrecupo)
    bool matriculaConfirmada; // Indica si ya confirmó su matrícula

public:
    // Constructor que inicializa datos de Usuario y los atributos propios del estudiante
    Estudiante(const std::string& id, const std::string& nombre, int cicloActual,
               int creditosBase, int creditosExtra);
    virtual ~Estudiante() = default; // Destructor virtual seguro para herencia

    void mostrarMenu() override;          // Menú base por consola para el rol Estudiante
    int getLimiteCreditos() const;        // Devuelve creditosBase + creditosExtra
    virtual std::string getTipoEstudiante() const = 0; // Método virtual puro: Regular o Sobrecupo
    bool estaConfirmada() const;          // Indica si la matrícula ya fue confirmada
    void confirmarMatricula();            // Marca la matrícula como confirmada

    bool operator==(const Estudiante& otro) const; // Compara dos estudiantes por su ID
};

#endif
