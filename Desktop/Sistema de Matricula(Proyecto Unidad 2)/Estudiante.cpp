#include "Estudiante.h"

Estudiante::Estudiante(string id,string nombre,int cicloActual,int creditosBase,int creditosExtra):Usuario(id,nombre){
    this->cicloActual=cicloActual;
    this->creditosBase=creditosBase;
    this->creditosExtra=creditosExtra;
    matriculaConfirmada=false;
}

void Estudiante::mostrarMenu(){
    cout<<"\n--- MENU ESTUDIANTE ---"<<endl;
    cout<<"Codigo: "<<id<<endl;
    cout<<"Nombre: "<<nombre<<endl;
    cout<<"Ciclo actual: "<<cicloActual<<endl;
    cout<<"Tipo: "<<getTipoEstudiante()<<endl;
    cout<<"Limite de creditos: "<<getLimiteCreditos()<<endl;
}

int Estudiante::getLimiteCreditos(){
    return creditosBase+creditosExtra;
}

bool Estudiante::estaConfirmada(){
    return matriculaConfirmada;
}

void Estudiante::confirmarMatricula(){
    matriculaConfirmada=true;
}

bool Estudiante::operator==(Estudiante& otro){
    return id==otro.id;
}
