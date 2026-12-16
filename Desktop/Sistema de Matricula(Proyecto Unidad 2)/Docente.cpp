#include "Docente.h"

Docente::Docente(string id,string nombre):Usuario(id,nombre){
}

void Docente::mostrarMenu(){
    cout<<"\n--- MENU DOCENTE ---"<<endl;
    cout<<"Codigo: "<<id<<endl;
    cout<<"Nombre: "<<nombre<<endl;
}

void Docente::verCargaAsignada(){
    cout<<"Consulta de carga academica del docente."<<endl;
}
