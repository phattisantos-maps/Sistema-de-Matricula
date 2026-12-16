# Sistema de Matrícula Universitaria (C++ / POO)

Aplicación de consola desarrollada en **C++17** bajo Programación Orientada a Objetos (POO) para gestionar ciclos académicos, cursos, secciones/turnos, docentes, estudiantes (regulares y con sobrecupo), matrículas y reportes en texto plano.

ejecucion en consola :
g++ -std=c++17 -Wall -Wextra *.cpp -o main.exe; if ($?) { .\main.exe }

---

## Arquitectura y Clases Principales

* **Jerarquía de Usuarios (`Usuario`)**
  * `Usuario` *(abstracta)*: clase base con `id`, `nombre`, getters y el método virtual puro `mostrarMenu()`.
  * `Administrador`: configura ciclos, registra docentes, crea cursos, secciones/turnos, modifica cupos, otorga sobrecupo y genera reportes.
  * `Docente`: consulta la lista compartida de docentes (`RegistroDocente`) y revisa su carga asignada (`verCargaAsignada()`).
  * `Estudiante` *(abstracta)*: gestiona créditos base y extra (`getLimiteCreditos()`), secciones elegidas, estado de matrícula y navegación por el portal de matrícula.
    * `EstudianteRegular`: estudiante con límite de créditos estándar.
    * `EstudianteSobrecupo`: estudiante con créditos adicionales respaldados por una `resolucion`.

* **Dominio Académico y Matrícula**
  * `Curso`: representa el curso con `codigo`, `nombre` y `creditos`.
  * `SeccionTurno`: compone un `Curso` y administra `turno`, `docenteId`, `dia`, `horaInicio`, `horaFin`, `cupoMaximo`, `inscritos`, validación de cruces horarios (`hayCruce()`) y control de cupos (`tieneCupo()`, `registrarAlumno()`, `liberarAlumno()`).
  * `Matricula`: asocia `codigoMatricula`, `estudianteId`, `ciclo`, estado de confirmación (`confirmada`) y `codigosSeccion`, con operaciones para agregar/quitar secciones, confirmar e imprimir resúmenes (`imprimir()`).

* **Controlador Central (`SistemaMatriculas`)**
  * Centraliza `cicloHabilitado`, `cicloAbierto`, `usuarios`, `cursos`, `secciones` y `matriculas`, liberando la memoria dinámica en su destructor.
  * Gestiona búsquedas, registro de estudiantes regulares, conversión a sobrecupo, validación de matrícula (`puedeMatricularSeccion()`, `registrarSeccionEnMatricula()`, `quitarSeccionDeMatricula()`, `confirmarMatricula()`), carga/guardado de datos y exportación de reportes en `.txt`.

---

## Diagrama de Clases

```mermaid
classDiagram
    class Usuario {
        <<abstract>>
        #string id
        #string nombre
        +Usuario(id: string, nombre: string)
        +virtual ~Usuario()
        +mostrarMenu()* void
        +getId() string
        +getNombre() string
    }

    class Administrador {
        -SistemaMatriculas* sistema
        +Administrador(id: string, nombre: string)
        +Administrador(id: string, nombre: string, sistema: SistemaMatriculas*)
        +mostrarMenu() void
        +agregarDocente(idDocente: string, nombreDocente: string) void
        +configurarCiclo(ciclo: int, limiteBase: int, activo: bool) void
        +crearCurso(codigo: string, nombre: string, creditos: int) void
        +crearTurno(codigoCurso: string, turno: string, docenteId: string, dia: string, horaInicio: int, horaFin: int, cupoMaximo: int) bool
        +editarCupo(codigoSeccion: string, nuevoCupo: int) bool
        +otorgarSobrecupo(estudianteId: string, extra: int, resolucion: string) bool
    }

    class RegistroDocente {
        +string id
        +string nombre
    }

    class Docente {
        -SistemaMatriculas* sistema
        +Docente(id: string, nombre: string)
        +Docente(id: string, nombre: string, sistema: SistemaMatriculas*)
        +mostrarMenu() void
        +verCargaAsignada() const void
        +obtenerListaCompartida() vector~RegistroDocente~ {static}
        +agregarDocenteCompartido(id: string, nombre: string) {static} void
    }

    class Estudiante {
        <<abstract>>
        #int cicloActual
        #int creditosBase
        #int creditosExtra
        #bool matriculaConfirmada
        #vector~string~ seccionesElegidas
        #SistemaMatriculas* sistema
        +Estudiante(id: string, nombre: string, cicloActual: int, creditosBase: int, creditosExtra: int)
        +Estudiante(id: string, nombre: string, cicloActual: int, creditosBase: int, creditosExtra: int, sistema: SistemaMatriculas*)
        +mostrarMenu() void
        +getLimiteCreditos() const int
        +getCicloActual() const int
        +getCreditosBase() const int
        +getTipoEstudiante()* const string
        +estaConfirmada() const bool
        +confirmarMatricula() void
        +setSistema(sistema: SistemaMatriculas*) void
        +operator==(otro: Estudiante) const bool
    }

    class EstudianteRegular {
        +EstudianteRegular(id: string, nombre: string, cicloActual: int, creditosBase: int, creditosExtra: int)
        +getTipoEstudiante() const string
    }

    class EstudianteSobrecupo {
        -string resolucion
        +EstudianteSobrecupo(id: string, nombre: string, cicloActual: int, creditosBase: int, creditosExtra: int, resolucion: string)
        +getTipoEstudiante() const string
    }

    class Curso {
        -string codigo
        -string nombre
        -int creditos
        +Curso(codigo: string, nombre: string, creditos: int)
        +getCodigo() const string
        +getNombre() const string
        +getCreditos() const int
    }

    class SeccionTurno {
        -string codigoSeccion
        -string turno
        -string docenteId
        -string dia
        -int horaInicio
        -int horaFin
        -int cupoMaximo
        -int inscritos
        -Curso curso
        +SeccionTurno(codigoSeccion: string, turno: string, docenteId: string, dia: string, horaInicio: int, horaFin: int, cupoMaximo: int, curso: Curso)
        +getCodigoSeccion() string
        +getCodigoCurso() string
        +getInscritos() int
        +setCupoMaximo(nuevoCupo: int) bool
        +hayCruce(diaOtro: string, inicioOtro: int, finOtro: int) bool
        +tieneCupo() bool
        +registrarAlumno() bool
        +liberarAlumno() bool
        +mostrar() void
        +getTurno() const string
        +getDocenteId() const string
        +getDia() const string
        +getHoraInicio() const int
        +getHoraFin() const int
        +getCupoMaximo() const int
    }

    class Matricula {
        -string codigoMatricula
        -string estudianteId
        -int ciclo
        -bool confirmada
        -vector~string~ codigosSeccion
        +Matricula(codigoMatricula: string, estudianteId: string, ciclo: int)
        +getCodigoMatricula() const string
        +getEstudianteId() const string
        +getCiclo() const int
        +estaConfirmada() const bool
        +getCodigosSeccion() const vector~string~
        +agregarSeccion(codigoSeccion: string) bool
        +quitarSeccion(codigoSeccion: string) bool
        +confirmar() bool
        +imprimir(os: ostream) const ostream&
    }

    class SistemaMatriculas {
        -int cicloHabilitado
        -bool cicloAbierto
        -vector~Usuario*~ usuarios
        -vector~Curso~ cursos
        -vector~SeccionTurno*~ secciones
        -vector~Matricula~ matriculas
        +SistemaMatriculas()
        +~SistemaMatriculas()
        +buscarCurso(codigoCurso: string) Curso*
        +buscarSeccion(codigoSeccion: string) SeccionTurno*
        +buscarEstudiante(estudianteId: string) Estudiante*
        +agregarUsuario(u: Usuario*) void
        +registrarEstudianteRegular(nombre: string) EstudianteRegular*
        +convertirASobrecupo(estudianteId: string, extra: int, resolucion: string) bool
        +guardarDatos() const bool
        +cargarDatos() bool
        +exportarReporteTxt(ruta: string) const bool
        +inicializarDatosPredeterminados() void
        +configurarCicloActual(ciclo: int, abierto: bool) void
        +registrarDocente(nombre: string) string
        +crearCurso(nombre: string, creditos: int) string
        +crearSeccion(codigoCurso: string, turno: string, docenteId: string, dia: string, horaInicio: int, horaFin: int, cupoMaximo: int) string
        +getUsuarios() const vector~Usuario*~
        +getCursos() const vector~Curso~
        +getSecciones() const vector~SeccionTurno*~
        +getMatriculas() const vector~Matricula~
        +agregarMatricula(matricula: Matricula) void
        +getCicloHabilitado() const int
        +estaCicloAbierto() const bool
        +registrarSeccionEnMatricula(estudianteId: string, codigoSeccion: string) bool
        +puedeMatricularSeccion(estudianteId: string, codigoSeccion: string) bool
        +quitarSeccionDeMatricula(estudianteId: string, codigoSeccion: string) bool
        +confirmarMatricula(estudianteId: string) bool
        +buscarMatricula(estudianteId: string) const Matricula*
    }

    Usuario <|-- Administrador : herencia
    Usuario <|-- Docente : herencia
    Usuario <|-- Estudiante : herencia
    Estudiante <|-- EstudianteRegular : herencia
    Estudiante <|-- EstudianteSobrecupo : herencia

    Administrador "0..*" --> "0..1" SistemaMatriculas : usa
    Docente "0..*" --> "0..1" SistemaMatriculas : consulta
    Estudiante "0..*" --> "0..1" SistemaMatriculas : matricula
    Docente "1" *-- "0..*" RegistroDocente : lista compartida

    SeccionTurno "0..*" *-- "1" Curso : composicion
    Matricula "0..*" --> "0..*" SeccionTurno : codigosSeccion
    Matricula "0..*" --> "1" Estudiante : estudianteId

    SistemaMatriculas "1" *-- "0..*" Usuario : gestiona
    SistemaMatriculas "1" *-- "0..*" Curso : gestiona
    SistemaMatriculas "1" *-- "0..*" SeccionTurno : gestiona
    SistemaMatriculas "1" *-- "0..*" Matricula : gestiona
