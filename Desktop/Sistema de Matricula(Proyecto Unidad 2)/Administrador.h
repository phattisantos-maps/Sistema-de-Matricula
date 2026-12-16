#ifndef ADMINISTRADOR_H
#define ADMINISTRADOR_H
#include "Usuario.h"

class Administrador:public Usuario{
	public:
    	Administrador(string id,string nombre);
    	void mostrarMenu();
};

#endif
