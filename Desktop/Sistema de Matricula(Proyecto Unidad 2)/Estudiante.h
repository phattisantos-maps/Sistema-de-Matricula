#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H
#include "Usuario.h"

class Estudiante:public Usuario{
	protected:
    	int cicloActual;
    	int creditosBase;
    	int creditosExtra;
    	bool matriculaConfirmada;
	public:
    	Estudiante(string id,string nombre,int cicloActual,int creditosBase,int creditosExtra);
    	void mostrarMenu();
    	int getLimiteCreditos();
    	virtual string getTipoEstudiante() const =0;
    	bool estaConfirmada();
    	void confirmarMatricula();
    	bool operator==(Estudiante& otro);
};

#endif
