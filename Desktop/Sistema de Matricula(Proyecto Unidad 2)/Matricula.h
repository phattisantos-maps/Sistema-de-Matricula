#ifndef MATRICULA_H // Evita que este archivo se incluya más de una vez en la compilación
#define MATRICULA_H

#include <string>   // Para manejar códigos como codigoMatricula y estudianteId
#include <vector>   // Para almacenar la lista de códigos de sección matriculados
#include <ostream>  // Para imprimir la matrícula en consola o en un archivo de reporte

class Matricula {
private:
    std::string codigoMatricula;           // Identificador único de la matrícula (ej. "MAT-2026-01")
    std::string estudianteId;              // ID del estudiante dueño de esta matrícula
    int ciclo;                             // Ciclo lectivo al que corresponde la matrícula
    bool confirmada;                       // Indica si ya fue confirmada (bloquea cambios si es true)
    std::vector<std::string> codigosSeccion; // Lista de códigos de SeccionTurno agregados

public:
    // Constructor: crea una matrícula nueva sin confirmar y con lista de secciones vacía
    Matricula(const std::string& codigoMatricula, const std::string& estudianteId, int ciclo);

    std::string getCodigoMatricula() const; // Devuelve el código de la matrícula
    std::string getEstudianteId() const;    // Devuelve el ID del estudiante vinculado
    int getCiclo() const;                   // Devuelve el ciclo de la matrícula
    bool estaConfirmada() const;            // Indica si la matrícula ya está confirmada
    const std::vector<std::string>& getCodigosSeccion() const; // Devuelve las secciones inscritas

    bool agregarSeccion(const std::string& codigoSeccion); // Añade una sección si no está confirmada ni duplicada
    bool quitarSeccion(const std::string& codigoSeccion);  // Elimina una sección si no está confirmada
    bool confirmar();                                       // Confirma la matrícula si tiene al menos una sección
    std::ostream& imprimir(std::ostream& os) const;         // Escribe el resumen de la matrícula en el flujo os
};

#endif
