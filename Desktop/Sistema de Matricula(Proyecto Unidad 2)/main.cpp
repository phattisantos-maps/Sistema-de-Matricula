#include <iostream>                  // Entrada y salida estándar por consola (cin, cout)
#include <vector>                    // Contenedor dinámico para almacenar punteros Usuario*
#include <string>                    // Manejo de cadenas de texto (string, getline, to_string)
#include "Usuario.h"                 // Clase base abstracta de todos los roles
#include "Administrador.h"           // Subclase de usuario con privilegios administrativos
#include "Docente.h"                 // Subclase de usuario para consulta de carga
#include "Estudiante.h"              // Clase base abstracta para estudiantes
#include "Estudianteregular.h"       // Subclase concreta de estudiante regular
#include "EstudianteSobrecupo.h"     // Subclase concreta de estudiante con sobrecupo

using namespace std;

int main() {
    vector<Usuario*> usuarios;       // Inicia vacío: los usuarios se crean o registran en ejecución

    int opcion = -1;                 // Guarda la opción elegida en el menú principal

    do {
        cout << "\n==================================" << endl; // Encabezado superior del menú
        cout << " SISTEMA DE MATRICULAS UNIVERSITARIAS" << endl; // Título del sistema
        cout << "==================================" << endl; // Encabezado inferior del menú
        cout << "1. Administrador" << endl; // Acceso directo al rol Administrador
        cout << "2. Docente" << endl;       // Lista de docentes y acceso al menú del elegido
        cout << "3. Estudiante" << endl;    // Lista de estudiantes y opción de registrarse
        cout << "0. Salir" << endl;         // Cierra el programa
        cout << "Seleccione rol: ";
        cin >> opcion;               // Lee la opción del menú principal

        if (opcion == 1) {
            // Busca si ya existe un Administrador; si no, crea uno por defecto y entra directo
            Administrador* admin = nullptr;                      // Puntero para ubicar al administrador
            for (Usuario* u : usuarios) {                        // Recorre todos los usuarios registrados
                admin = dynamic_cast<Administrador*>(u);         // Verifica de forma segura si es Administrador
                if (admin != nullptr) break;                     // Detiene la búsqueda al hallar el primero
            }

            if (admin == nullptr) {                              // Si aún no existía uno
                admin = new Administrador("ADM-01", "Admin");    // Crea instancia por defecto sin pedir datos
                usuarios.push_back(admin);                       // Lo guarda en el vector para liberarlo al salir
            }

            admin->mostrarMenu();                                // Entra directo al menú del administrador
        }
        else if (opcion == 2) {
            // --- SELECCIÓN DE DOCENTE DESDE LISTA ---
            vector<Docente*> listaDocentes;                      // Lista temporal solo con objetos Docente
            for (Usuario* u : usuarios) {                        // Recorre todos los usuarios del sistema
                Docente* doc = dynamic_cast<Docente*>(u);        // Comprueba si el usuario es de tipo Docente
                if (doc != nullptr) {                            // Si la conversión es válida
                    listaDocentes.push_back(doc);                // Agrega el docente a la lista seleccionable
                }
            }

            cout << "\n--- SELECCIONAR DOCENTE ---" << endl;
            if (listaDocentes.empty()) {                         // Si aún no hay docentes registrados
                cout << "No hay docentes registrados. Registre uno desde Administrador." << endl;
            } else {
                for (size_t i = 0; i < listaDocentes.size(); ++i) {
                    cout << (i + 1) << ". " << listaDocentes[i]->getNombre()
                         << " [" << listaDocentes[i]->getId() << "]" << endl; // Muestra cada docente disponible
                }
                cout << "0. Volver" << endl;
                cout << "Elija un docente: ";

                int subOp;
                cin >> subOp;                                    // Lee el docente seleccionado

                if (subOp >= 1 && subOp <= (int)listaDocentes.size()) {
                    listaDocentes[subOp - 1]->mostrarMenu();     // Abre el menú del docente elegido
                } else if (subOp != 0) {
                    cout << "Opcion no valida." << endl;
                }
            }
        }
        else if (opcion == 3) {
            // --- ACCESO Y REGISTRO DE ESTUDIANTE ---
            vector<Estudiante*> listaEstudiantes;                // Lista temporal con Regular y Sobrecupo
            for (Usuario* u : usuarios) {                        // Recorre todos los usuarios del sistema
                Estudiante* est = dynamic_cast<Estudiante*>(u);  // Verifica si el usuario es un Estudiante
                if (est != nullptr) {                            // Si la conversión es válida
                    listaEstudiantes.push_back(est);             // Lo agrega a la lista de estudiantes
                }
            }

            cout << "\n--- ACCESO ESTUDIANTE ---" << endl;
            if (listaEstudiantes.empty()) {                      // Si todavía no hay estudiantes registrados
                cout << "(Aun no hay estudiantes registrados)" << endl;
            } else {
                for (size_t i = 0; i < listaEstudiantes.size(); ++i) {
                    cout << (i + 1) << ". " << listaEstudiantes[i]->getNombre()
                         << " [" << listaEstudiantes[i]->getId() << "] - "
                         << listaEstudiantes[i]->getTipoEstudiante() << endl; // Muestra nombre, ID y tipo
                }
            }

            int opRegistro = listaEstudiantes.size() + 1;        // Calcula el número de opción para registrarse
            cout << opRegistro << ". Registrarse como nuevo estudiante" << endl;
            cout << "0. Volver" << endl;
            cout << "Elija una opcion: ";

            int subOp;
            cin >> subOp;                                        // Lee la opción del submenú de estudiante

            if (subOp >= 1 && subOp <= (int)listaEstudiantes.size()) {
                listaEstudiantes[subOp - 1]->mostrarMenu();      // Entra al menú del estudiante seleccionado
            }
            else if (subOp == opRegistro) {
                cin.ignore();                                    // Limpia el salto de línea pendiente antes de getline
                string nombre;
                int ciclo = 1;                                   // Ciclo inicial por defecto
                int creditosBase = 22;                           // Créditos base por defecto
                int creditosExtra = 0;                           // Sin créditos extra al registrarse como regular

                cout << "Ingrese su nombre completo: ";
                getline(cin, nombre);                            // Lee el nombre completo con espacios
                cout << "Ingrese su ciclo actual: ";
                cin >> ciclo;                                    // Lee el ciclo del estudiante

                string nuevoId = "EST-" + to_string(listaEstudiantes.size() + 1); // Genera ID correlativo
                EstudianteRegular* nuevoEst = new EstudianteRegular(
                    nuevoId, nombre, ciclo, creditosBase, creditosExtra
                );                                               // Crea el nuevo estudiante regular en memoria dinámica

                usuarios.push_back(nuevoEst);                    // Guarda el nuevo estudiante en el sistema
                cout << "Registrado como Estudiante Regular con ID: " << nuevoId << endl;
                nuevoEst->mostrarMenu();                         // Abre su menú de estudiante tras registrarse
            }
            else if (subOp != 0) {
                cout << "Opcion no valida." << endl;
            }
        }
        else if (opcion != 0) {
            cout << "Opcion no valida." << endl;                // Avisa si la opción principal no existe
        }
    } while (opcion != 0);                                       // Repite hasta que el usuario elija 0

    // Libera toda la memoria asignada con 'new' antes de salir del programa
    for (Usuario* u : usuarios) {
        delete u;                                                // Llama al destructor virtual de cada subclase
    }
    usuarios.clear();                                            // Limpia el vector de punteros

    cout << "Saliendo del sistema..." << endl;
    return 0;                                                    // Finalización correcta del programa
}
