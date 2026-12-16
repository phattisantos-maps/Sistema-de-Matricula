#ifndef USUARIO_H
#define USUARIO_H
#include <iostream>
#include <string>
using namespace std;

class Usuario{
	protected:
    	string id;
    	string nombre;
	public:
    	Usuario(string id,string nombre);
    	virtual ~Usuario();
    	virtual void mostrarMenu()=0;
    	string getId();
    	string getNombre();
};

#endif
