#include "SistemaMatriculas.h"
#include <fstream>   // Para lectura y escritura de archivos (ifstream, ofstream)
#include <iostream>

SistemaMatriculas::SistemaMatriculas()
    : cicloHabilitado(1), cicloAbierto(false) {} // Inicia en ciclo 1 y cerrado hasta que Admin lo abra

SistemaMatriculas::~SistemaMatriculas() {
    for (Usuario* u : usuarios) {
        delete u; // Libera cada objeto Usuario reservado con new
    }
    for (SeccionTurno* s : secciones) {
        delete s; // Libera cada objeto SeccionTurno reservado con new
    }
}

Curso* SistemaMatriculas::buscarCurso(const std::string& codigoCurso) {
    for (size_t i = 0; i < cursos.size(); ++i) {
        if (cursos[i].getCodigo() == codigoCurso) {
            return &cursos[i]; // Devuelve la dirección del curso encontrado
        }
    }
    return nullptr; // Retorna nulo si no existe
}

SeccionTurno* SistemaMatriculas::buscarSeccion(const std::string& codigoSeccion) {
    for (SeccionTurno* s : secciones) {
        if (s->getCodigoSeccion() == codigoSeccion) {
            return s; // Devuelve el puntero a la sección encontrada
        }
    }
    return nullptr; // Retorna nulo si no existe
}

Estudiante* SistemaMatriculas::buscarEstudiante(const std::string& estudianteId) {
    for (Usuario* u : usuarios) {
        if (u->getId() == estudianteId) {
            return dynamic_cast<Estudiante*>(u); // Devuelve Estudiante* solo si el usuario es estudiante
        }
    }
    return nullptr;
}

void SistemaMatriculas::agregarUsuario(Usuario* u) {
    if (u != nullptr) {
        usuarios.push_back(u); // Agrega el puntero al vector general
    }
}

EstudianteRegular* SistemaMatriculas::registrarEstudianteRegular(const std::string& nombre, int ciclo) {
    int contador = 1;
    for (Usuario* u : usuarios) {
        if (dynamic_cast<Estudiante*>(u) != nullptr) contador++; // Cuenta estudiantes actuales para el ID
    }
    std::string id = "EST-" + std::to_string(contador);
    EstudianteRegular* nuevo = new EstudianteRegular(id, nombre, ciclo, 22, 0); // Crea el estudiante regular
    usuarios.push_back(nuevo); // Lo registra en el sistema
    return nuevo;
}

bool SistemaMatriculas::convertirASobrecupo(const std::string& estudianteId, int extra, const std::string& resolucion) {
    for (size_t i = 0; i < usuarios.size(); ++i) {
        Estudiante* est = dynamic_cast<Estudiante*>(usuarios[i]);
        if (est != nullptr && est->getId() == estudianteId) {
            // Crea la nueva instancia EstudianteSobrecupo conservando sus datos base
            EstudianteSobrecupo* conSobrecupo = new EstudianteSobrecupo(
                est->getId(), est->getNombre(), 1, 22, extra, resolucion
            );
            delete usuarios[i];           // Libera el objeto EstudianteRegular anterior
            usuarios[i] = conSobrecupo;   // Reemplaza el puntero en la misma posición
            return true;
        }
    }
    return false; // No se encontró el estudiante
}
