#ifndef DOCENTE_H // Evita inclusión múltiple
#define DOCENTE_H

#include "Usuario.h" // Hereda de Usuario
#include <string>

class Docente : public Usuario {
public:
    Docente(const std::string& id, const std::string& nombre); // Constructor del docente
    void mostrarMenu() override;  // Muestra el menú del docente en consola
    void verCargaAsignada() const; // Muestra las secciones asignadas al docente
};

#endif
