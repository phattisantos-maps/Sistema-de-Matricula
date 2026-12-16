#include "Usuario.h"

Usuario::Usuario(string id,string nombre){
    this->id=id;
    this->nombre=nombre;
}

Usuario::~Usuario(){
}

string Usuario::getId(){
    return id;
}

string Usuario::getNombre(){
    return nombre;
}
