#include "Administrador.h"

Administrador::Administrador(string id,string nombre):Usuario(id,nombre){
}

void Administrador::mostrarMenu(){
    cout<<"\n--- MENU ADMINISTRADOR ---"<<endl;
    cout<<"Codigo: "<<id<<endl;
    cout<<"Nombre: "<<nombre<<endl;
    cout<<"Administracion del sistema"<<endl;
}
