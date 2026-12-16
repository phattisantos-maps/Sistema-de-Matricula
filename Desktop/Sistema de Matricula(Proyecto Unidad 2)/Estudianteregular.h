#ifndef ESTUDIANTEREGULAR_H
#define ESTUDIANTEREGULAR_H

#include "Estudiante.h"
#include <string>

class EstudianteRegular : public Estudiante {
public:
    EstudianteRegular(const std::string& id, const std::string& nombre,
                      int cicloActual, int creditosBase, int creditosExtra);

    // Debe tener exactamente la misma firma (incluyendo 'const') que en Estudiante
    std::string getTipoEstudiante() const override;
};

#endif
