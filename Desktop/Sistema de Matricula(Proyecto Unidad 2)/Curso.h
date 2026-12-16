#ifndef CURSO_H 
#define CURSO_H

#include <string>
using namespace std;
class Curso {
private:
    string codigo;   // ej. "INF-102"
    string nombre;   
    int creditos;         

public:
    
    Curso(const std::string& codigo, const std::string& nombre, int creditos);

    string getCodigo() const;  
    string getNombre() const;  
    int getCreditos() const;         
};

#endif
