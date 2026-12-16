#ifndef SECCION_TURNO_H
#define SECCION_TURNO_H
#include "Curso.h"
#include <iostream>

class SeccionTurno{
	private:
    	string codigoSeccion;
    	string turno;
    	string docenteId;
    	string dia;
    	int horaInicio;
    	int horaFin;
    	int cupoMaximo;
    	int inscritos;
    	Curso curso;
	public:
    	SeccionTurno(string codigoSeccion,string turno,string docenteId,string dia,int horaInicio,int horaFin,int cupoMaximo,Curso curso);
    	string getCodigoSeccion();
    	string getCodigoCurso();
    	int getInscritos();
    	bool setCupoMaximo(int nuevoCupo);
    	bool hayCruce(string diaOtro,int inicioOtro,int finOtro);
    	bool tieneCupo();
    	bool registrarAlumno();
    	void mostrar();
};

#endif
