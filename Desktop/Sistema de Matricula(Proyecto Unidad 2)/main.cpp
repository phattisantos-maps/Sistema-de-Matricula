#include <iostream>                 
#include <vector>                  
#include <string>                
#include "Usuario.h"              
#include "Administrador.h"         
#include "Docente.h"                
#include "Estudiante.h"              
#include "Estudianteregular.h"      
#include "EstudianteSobrecupo.h"     

using namespace std;

int main() {
    vector<Usuario*> usuarios;       // Inicia vacío: los usuarios se crean o registran en ejecución

    int opcion = -1;              

    do {
        cout << "\n==================================" << endl; 
        cout << " SISTEMA DE MATRICULAS UNIVERSITARIAS" << endl; 
        cout << "==================================" << endl; 
        cout << "1. Administrador" << endl; 
        cout << "2. Docente" << endl;       
        cout << "3. Estudiante" << endl;  
        cout << "0. Salir" << endl;       
        cout << "Seleccione rol: ";
        cin >> opcion;              

        if (opcion == 1) {
           
            Administrador* admin = nullptr;                      
            for (Usuario* u : usuarios) {                        
                admin = dynamic_cast<Administrador*>(u);         
                if (admin != nullptr) break;                    
            }

            if (admin == nullptr) {                             
                admin = new Administrador("ADM-01", "Admin");   
                usuarios.push_back(admin);                      
            }

            admin->mostrarMenu();                               
        }
        else if (opcion == 2) {
            // --- SELECCIÓN DE DOCENTE DESDE LISTA ---
            vector<Docente*> listaDocentes;                      
            for (Usuario* u : usuarios) {                        
                Docente* doc = dynamic_cast<Docente*>(u);        
                if (doc != nullptr) {                            
                    listaDocentes.push_back(doc);               
                }
            }

            cout << "\n--- SELECCIONAR DOCENTE ---" << endl;
            if (listaDocentes.empty()) {                        
                cout << "No hay docentes registrados. Registre uno desde Administrador." << endl;
            } else {
                for (size_t i = 0; i < listaDocentes.size(); ++i) {
                    cout << (i + 1) << ". " << listaDocentes[i]->getNombre()
                         << " [" << listaDocentes[i]->getId() << "]" << endl; 
                }
                cout << "0. Volver" << endl;
                cout << "Elija un docente: ";

                int subOp;
                cin >> subOp;                                   

                if (subOp >= 1 && subOp <= (int)listaDocentes.size()) {
                    listaDocentes[subOp - 1]->mostrarMenu();     
                } else if (subOp != 0) {
                    cout << "Opcion no valida." << endl;
                }
            }
        }
        else if (opcion == 3) {
            // --- ACCESO Y REGISTRO DE ESTUDIANTE ---
            vector<Estudiante*> listaEstudiantes;              
            for (Usuario* u : usuarios) {                        
                Estudiante* est = dynamic_cast<Estudiante*>(u); 
                if (est != nullptr) {                           
                    listaEstudiantes.push_back(est);            
                }
            }

            cout << "\n--- ACCESO ESTUDIANTE ---" << endl;
            if (listaEstudiantes.empty()) {                     
                cout << "(Aun no hay estudiantes registrados)" << endl;
            } else {
                for (size_t i = 0; i < listaEstudiantes.size(); ++i) {
                    cout << (i + 1) << ". " << listaEstudiantes[i]->getNombre()
                         << " [" << listaEstudiantes[i]->getId() << "] - "
                         << listaEstudiantes[i]->getTipoEstudiante() << endl; 
                }
            }

            int opRegistro = listaEstudiantes.size() + 1;       
            cout << opRegistro << ". Registrarse como nuevo estudiante" << endl;
            cout << "0. Volver" << endl;
            cout << "Elija una opcion: ";

            int subOp;
            cin >> subOp;                                      

            if (subOp >= 1 && subOp <= (int)listaEstudiantes.size()) {
                listaEstudiantes[subOp - 1]->mostrarMenu();     
            }
            else if (subOp == opRegistro) {
                cin.ignore();                                   
                string nombre;
                int ciclo = 1;                                  
                int creditosBase = 22;                          
                int creditosExtra = 0;                          

                cout << "Ingrese su nombre completo: ";
                getline(cin, nombre);                            
                cin >> ciclo;                                    

                string nuevoId = "EST-" + to_string(listaEstudiantes.size() + 1); 
                EstudianteRegular* nuevoEst = new EstudianteRegular(
                    nuevoId, nombre, ciclo, creditosBase, creditosExtra
                );                                               

                usuarios.push_back(nuevoEst);                   
                cout << "Registrado como Estudiante Regular con ID: " << nuevoId << endl;
                nuevoEst->mostrarMenu();                      
            }
            else if (subOp != 0) {
                cout << "Opcion no valida." << endl;
            }
        }
        else if (opcion != 0) {
            cout << "Opcion no valida." << endl;                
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
