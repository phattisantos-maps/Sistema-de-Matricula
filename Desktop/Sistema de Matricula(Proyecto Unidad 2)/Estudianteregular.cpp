#include "EstudianteRegular.h"

EstudianteRegular::EstudianteRegular(string id,string nombre,int cicloActual,int creditosBase,int creditosExtra):Estudiante(id,nombre,cicloActual,creditosBase,creditosExtra){
}

string EstudianteRegular::getTipoEstudiante(){
    return "Regular";
}
