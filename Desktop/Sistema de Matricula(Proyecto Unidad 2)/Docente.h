#ifndef DOCENTE_H // Evita doble inclusión
#define DOCENTE_H

#include "Usuario.h" // Clase base
#include <string>
#include <vector>

class SistemaMatriculas;

struct RegistroDocente {
    std::string id;     // ID del docente (ej. DOC-01)
    std::string nombre; // Nombre del docente
};

class Docente : public Usuario {
private:
    SistemaMatriculas* sistema;
public:
    Docente(const std::string& id, const std::string& nombre); // Constructor
    Docente(const std::string& id, const std::string& nombre, SistemaMatriculas* sistema);
    void mostrarMenu() override;  // Lista docentes y muestra carga al elegir uno
    void verCargaAsignada() const; // Muestra cursos, horario y cupos

    static std::vector<RegistroDocente>& obtenerListaCompartida(); // Lista compartida entre roles
    static void agregarDocenteCompartido(const std::string& id, const std::string& nombre); // Agrega docente a la lista compartida
};

#endif
