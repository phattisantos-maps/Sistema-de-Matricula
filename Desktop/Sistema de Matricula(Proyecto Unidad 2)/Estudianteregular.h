#ifndef ESTUDIANTE_REGULAR_H
#define ESTUDIANTE_REGULAR_H

#include "Estudiante.h"

class EstudianteRegular:public Estudiante{
	public:
    	EstudianteRegular(string id,string nombre,int cicloActual,int creditosBase,int creditosExtra);
    	string getTipoEstudiante();
};

#endif
