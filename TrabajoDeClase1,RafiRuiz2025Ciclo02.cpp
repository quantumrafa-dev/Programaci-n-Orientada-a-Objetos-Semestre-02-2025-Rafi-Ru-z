
//Nombre: Rafael Alfonso Ruíz García
//POO Sección 01
//Ciclo 02 2025
#include <iostream>
#include <string>

// --- CLASE BASE (PADRE) ---
class KeyInstitute {
protected: // Accesible para esta clase y sus clases hijas
    std::string materia;
    std::string docente;
    std::string horario;
    std::string nota; // Nota final de la materia

public:
    // Constructor de la clase base
    KeyInstitute(const std::string& materia, const std::string& docente, const std::string& horario) {
        this->materia = materia;
        this->docente = docente;
        this->horario = horario;
        this->nota = "Pendiente"; // Valor por defecto
        std::cout << "Se ha creado una nueva materia en el Key Institute." << std::endl;
    }

    // Método para mostrar información de la materia
    void nombreDeLaMateria() {
        std::cout << "El docente de la materia " << materia << " es " << docente 
                  << " y el horario es " << horario << "." << std::endl;
    }

    // Método para mostrar la nota final
    void mostrarNota() {
        std::cout << "La nota final de la materia " << materia << " es " << nota 
                  << ". Cualquier pregunta, acercarse a administración o esperar al final del curso para la nota final." << std::endl;
    }

    // Método para actualizar la nota
    void setNota(const std::string& nuevaNota) {
        nota = nuevaNota;
    }
};

// --- CLASE DERIVADA (HIJA) ---
class Universidad : public KeyInstitute { // Universidad "es un" KeyInstitute
private:
    int numeroDeSecciones; // Atributo propio de Universidad

public:
    // Constructor de la clase derivada
    Universidad(const std::string& materia, const std::string& docente, const std::string& horario, int secciones)
        : KeyInstitute(materia, docente, horario) { // Llama al constructor del padre
        this->numeroDeSecciones = secciones;
        std::cout << "Se ha especificado el número de secciones disponibles." << std::endl;
    }

    // Método propio
    void primeraSeccion() {
        std::cout << "La primera sección de la materia " << materia << " tiene 35 estudiantes." << std::endl;
    }

    // Método para mostrar todos los detalles
    void mostrarDetallesMateria() {
        std::cout << "--- Detalles de la materia ---" << std::endl;
        std::cout << "Materia: " << materia << std::endl;   
        std::cout << "Docente: " << docente << std::endl; 
        std::cout << "Horario: " << horario << std::endl; 
        std::cout << "Secciones: " << numeroDeSecciones << std::endl;
    }
};

// --- FUNCION PRINCIPAL ---
int main() {
    std::cout << "Generando una nueva materia..." << std::endl;

    // Crear objeto de la clase derivada
    Universidad primeraMateria("DP II", "Ricardo Berenja", "7AM", 2);

    std::cout << "\n--- Probando métodos ---\n";
    primeraMateria.nombreDeLaMateria();      // Método heredado de KeyInstitute
    primeraMateria.mostrarNota();            // Método heredado de KeyInstitute
    primeraMateria.primeraSeccion();         // Método propio de Universidad
    primeraMateria.mostrarDetallesMateria(); // Método propio de Universidad

    return 0;
}
