#ifndef ESTUDIANTESOBRECUPO_H // evita que se incluya mas de una vez
#define ESTUDIANTESOBRECUPO_H

#include "Estudiante.h"      
#include <string>

class EstudianteSobrecupo : public Estudiante {
private:
    std::string resolucion; 

public:
   
    EstudianteSobrecupo(const std::string& id, const std::string& nombre, int cicloActual,
                        int creditosBase, int creditosExtra, const std::string& resolucion);

    
    std::string getTipoEstudiante() const override ;
};

#endif
