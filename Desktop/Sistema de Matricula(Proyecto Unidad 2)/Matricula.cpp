#include "Matricula.h"
#include <algorithm> // Para usar std::find y std::remove al buscar o borrar secciones

// Inicializa los atributos y deja confirmada en false por defecto
Matricula::Matricula(const std::string& codigoMatricula, const std::string& estudianteId, int ciclo)
    : codigoMatricula(codigoMatricula), estudianteId(estudianteId), ciclo(ciclo), confirmada(false) {}

std::string Matricula::getCodigoMatricula() const {
    return codigoMatricula; // Retorna el código de matrícula
}

std::string Matricula::getEstudianteId() const {
    return estudianteId; // Retorna el ID del estudiante
}

int Matricula::getCiclo() const {
    return ciclo; // Retorna el número de ciclo
}

bool Matricula::estaConfirmada() const {
    return confirmada; // Retorna true si ya fue confirmada
}

const std::vector<std::string>& Matricula::getCodigosSeccion() const {
    return codigosSeccion; // Retorna referencia constante a los códigos de sección
}

bool Matricula::agregarSeccion(const std::string& codigoSeccion) {
    if (confirmada || codigoSeccion.empty()) {
        return false; // No permite modificar si ya está confirmada o el código está vacío
    }

    // Evita agregar dos veces exactamente el mismo código de sección
    auto it = std::find(codigosSeccion.begin(), codigosSeccion.end(), codigoSeccion);
    if (it != codigosSeccion.end()) {
        return false; // Ya estaba registrada esa sección
    }

    codigosSeccion.push_back(codigoSeccion); // Agrega el código de sección a la matrícula
    return true;
}

bool Matricula::quitarSeccion(const std::string& codigoSeccion) {
    if (confirmada) {
        return false; // Si ya se confirmó la matrícula, no se quitan secciones
    }

    // Busca la sección y la elimina del vector si existe
    auto it = std::find(codigosSeccion.begin(), codigosSeccion.end(), codigoSeccion);
    if (it == codigosSeccion.end()) {
        return false; // No se encontró la sección en la matrícula
    }

    codigosSeccion.erase(it); // Borra la sección encontrada
    return true;
}

bool Matricula::confirmar() {
    if (confirmada || codigosSeccion.empty()) {
        return false; // No confirma si ya estaba confirmada o no tiene cursos/secciones
    }

    confirmada = true; // Marca la matrícula como confirmada
    return true;
}

std::ostream& Matricula::imprimir(std::ostream& os) const {
    os << "Matricula: " << codigoMatricula // Imprime código de matrícula
       << " | Estudiante: " << estudianteId // Imprime ID del estudiante
       << " | Ciclo: " << ciclo // Imprime ciclo
       << " | Estado: " << (confirmada ? "Confirmada" : "Pendiente") << "\n"; // Imprime estado

    os << "Secciones (" << codigosSeccion.size() << "):\n"; // Muestra cantidad de secciones
    if (codigosSeccion.empty()) {
        os << "  (Sin secciones asignadas)\n"; // Avisa si aún no hay secciones
    } else {
        for (const std::string& cod : codigosSeccion) {
            os << "  - " << cod << "\n"; // Lista cada código de sección
        }
    }

    return os; // Devuelve el flujo para permitir encadenamiento (ej. m.imprimir(cout) << endl;)
}
