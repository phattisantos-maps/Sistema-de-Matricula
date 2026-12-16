#ifndef DOCENTE_H
#define DOCENTE_H
#include "Usuario.h"

class Docente:public Usuario{
	public:
    	Docente(string id,string nombre);
    	void mostrarMenu();
    	void verCargaAsignada();
};

#endif
