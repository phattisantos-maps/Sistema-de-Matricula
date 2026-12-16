#include "Estudianteregular.h"

EstudianteRegular::EstudianteRegular(const std::string& id, const std::string& nombre,
                                     int cicloActual, int creditosBase, int creditosExtra)
    : Estudiante(id, nombre, cicloActual, creditosBase, creditosExtra) {}

std::string EstudianteRegular::getTipoEstudiante() const {
    return "Regular";
}
