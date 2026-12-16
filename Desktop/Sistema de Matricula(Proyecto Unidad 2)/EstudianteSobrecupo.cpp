#include "EstudianteSobrecupo.h"


EstudianteSobrecupo::EstudianteSobrecupo(const std::string& id, const std::string& nombre,
                                         int cicloActual, int creditosBase, int creditosExtra,
                                         const std::string& resolucion)
    : Estudiante(id, nombre, cicloActual, creditosBase, creditosExtra), resolucion(resolucion) {}


std::string EstudianteSobrecupo::getTipoEstudiante() const {
    return "Sobrecupo (Res: " + resolucion + ")";
}
