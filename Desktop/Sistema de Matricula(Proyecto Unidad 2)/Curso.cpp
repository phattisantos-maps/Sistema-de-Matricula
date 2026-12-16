#include "Curso.h"

// Lista asigna los parámetros a los atributos privados
Curso::Curso(const std::string& codigo, const std::string& nombre, int creditos)
    : codigo(codigo), nombre(nombre), creditos(creditos) {}

std::string Curso::getCodigo() const {
    return codigo; 
}

std::string Curso::getNombre() const {
    return nombre; 
}

int Curso::getCreditos() const {
    return creditos; 
}
