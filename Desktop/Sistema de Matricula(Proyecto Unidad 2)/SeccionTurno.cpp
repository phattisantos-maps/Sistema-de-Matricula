#include "SeccionTurno.h"

SeccionTurno::SeccionTurno(string codigoSeccion,string turno,string docenteId,string dia,int horaInicio,int horaFin,int cupoMaximo,Curso curso):curso(curso){
    this->codigoSeccion=codigoSeccion;
    this->turno=turno;
    this->docenteId=docenteId;
    this->dia=dia;
    this->horaInicio=horaInicio;
    this->horaFin=horaFin;
    this->cupoMaximo=cupoMaximo;
    inscritos=0;
}

string SeccionTurno::getCodigoSeccion(){
    return codigoSeccion;
}

string SeccionTurno::getCodigoCurso(){
    return curso.getCodigo();
}

int SeccionTurno::getInscritos(){
    return inscritos;
}

bool SeccionTurno::setCupoMaximo(int nuevoCupo){
    if(nuevoCupo<inscritos || nuevoCupo<=0){
        return false;
    }
    cupoMaximo=nuevoCupo;
    return true;
}

bool SeccionTurno::hayCruce(string diaOtro,int inicioOtro,int finOtro){
    if(dia!=diaOtro){
        return false;
    }
    return inicioOtro<horaFin && finOtro>horaInicio;
}

bool SeccionTurno::tieneCupo(){
    return inscritos<cupoMaximo;
}

bool SeccionTurno::registrarAlumno(){
    if(!tieneCupo()){
        return false;
    }
    inscritos++;
    return true;
}

bool SeccionTurno::liberarAlumno(){
    if(inscritos<=0) return false;
    inscritos--;
    return true;
}

void SeccionTurno::mostrar(){
    cout<<"\nCodigo: "<<codigoSeccion<<endl;
    cout<<"Curso: "<<curso.getNombre()<<endl;
    cout<<"Turno: "<<turno<<endl;
    cout<<"Docente: "<<docenteId<<endl;
    cout<<"Dia: "<<dia<<endl;
    cout<<"Horario: "<<horaInicio<<" - "<<horaFin<<endl;
    cout<<"Inscritos: "<<inscritos<<"/"<<cupoMaximo<<endl;
}

string SeccionTurno::getTurno() const { return turno; }
string SeccionTurno::getDocenteId() const { return docenteId; }
string SeccionTurno::getDia() const { return dia; }
int SeccionTurno::getHoraInicio() const { return horaInicio; }
int SeccionTurno::getHoraFin() const { return horaFin; }
int SeccionTurno::getCupoMaximo() const { return cupoMaximo; }
