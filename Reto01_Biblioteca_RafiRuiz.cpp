// #Clase: Programación Orientada a Objetos
// #Tema: 1. Dominando la POO en C++: Clases, Objetos y Namespaces
// #Ejercicio: Reto 01
// #Descripción: Sistema de gestión de inventario de una biblioteca con clases y objetos en C++.
//               Permite añadir libros, mostrarlos, prestar y devolver, además de guardar y
//               recuperar el inventario desde un archivo de texto.
// #Autor: Rafael Alfonso Ruíz García 
// #Fecha: 2025-06-03
// #Estado: [Terminado con Bonus]

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

// Clase Libro: representa un libro en la biblioteca
class Libro {
public:
    std::string titulo;          
    std::string autor;           
    int anioPublicacion;         
    bool estaDisponible;         

    Libro() : anioPublicacion(0), estaDisponible(true) {}

    Libro(const std::string& t, const std::string& a, int anio, bool disponible = true)
        : titulo(t), autor(a), anioPublicacion(anio), estaDisponible(disponible) {}

    void mostrarDetallesCompletos() {
        std::cout << "Titulo: " << titulo << std::endl;
        std::cout << "Autor: " << autor << std::endl;
        std::cout << "Año: " << anioPublicacion << std::endl;
        std::cout << "Disponible: " << (estaDisponible ? "Si" : "No") << std::endl;
    }
};

// Clase Biblioteca: maneja toda la colección de libros
class Biblioteca {
private:
    std::vector<Libro> coleccion; 

public:
    void agregarLibro(const Libro& nuevoLibro) {
        for (auto& libro : coleccion) {
            if (libro.titulo == nuevoLibro.titulo) return; 
        }
        coleccion.push_back(nuevoLibro);
        std::cout << "Libro agregado correctamente." << std::endl;
    }

    void mostrarInventario() {
        if (coleccion.empty()) {
            std::cout << "La biblioteca esta vacia." << std::endl;
            return;
        }
        for (auto& libro : coleccion) {
            libro.mostrarDetallesCompletos();
            std::cout << "----------------------" << std::endl;
        }
    }

    Libro* buscarLibro(const std::string& tituloBuscado) {
        for (auto& libro : coleccion) {
            if (libro.titulo == tituloBuscado) return &libro;
        }
        return nullptr;
    }

    void prestarLibro(const std::string& tituloPrestamo) {
        Libro* libro = buscarLibro(tituloPrestamo);
        if (libro) {
            if (libro->estaDisponible) {
                libro->estaDisponible = false;
                std::cout << "Libro prestado correctamente." << std::endl;
            } else {
                std::cout << "El libro ya esta prestado." << std::endl;
            }
        } else {
            std::cout << "Libro no encontrado." << std::endl;
        }
    }

    void devolverLibro(const std::string& tituloDevolucion) {
        Libro* libro = buscarLibro(tituloDevolucion);
        if (libro) {
            if (!libro->estaDisponible) {
                libro->estaDisponible = true;
                std::cout << "Libro devuelto correctamente." << std::endl;
            } else {
                std::cout << "El libro ya estaba disponible." << std::endl;
            }
        } else {
            std::cout << "Libro no encontrado." << std::endl;
        }
    }

    void guardarEnArchivo(const std::string& nombreArchivo) {
        std::ofstream archivo(nombreArchivo);
        for (auto& libro : coleccion) {
            archivo << libro.titulo << ";"
                    << libro.autor << ";"
                    << libro.anioPublicacion << ";"
                    << libro.estaDisponible << "\n";
        }
    }

    void cargarDesdeArchivo(const std::string& nombreArchivo) {
        std::ifstream archivo(nombreArchivo);
        if (!archivo.is_open()) return; 

        std::string linea;
        while (std::getline(archivo, linea)) {
            if (linea.empty()) continue;
            std::stringstream ss(linea);
            std::string titulo, autor, anioStr, disponibleStr;
            std::getline(ss, titulo, ';');
            std::getline(ss, autor, ';');
            std::getline(ss, anioStr, ';');
            std::getline(ss, disponibleStr, ';');

            Libro libro;
            libro.titulo = titulo;
            libro.autor = autor;
            libro.anioPublicacion = std::stoi(anioStr);
            libro.estaDisponible = (disponibleStr == "1");

            agregarLibro(libro); 
        }
    }

    void inicializarLibros() {
        std::vector<Libro> iniciales = {
            {"Cien años de soledad", "Gabriel García Márquez", 1967},
            {"Don Quijote de la Mancha", "Miguel de Cervantes", 1605},
            {"1984", "George Orwell", 1949},
            {"El principito", "Antoine de Saint-Exupéry", 1943},
            {"Crimen y castigo", "Fiódor Dostoyevski", 1866},
            {"La sombra del viento", "Carlos Ruiz Zafón", 2001},
            {"Orgullo y prejuicio", "Jane Austen", 1813},
            {"El nombre de la rosa", "Umberto Eco", 1980},
            {"Rayuela", "Julio Cortázar", 1963},
            {"Fahrenheit 451", "Ray Bradbury", 1953},
            {"Los Juegos del Hambre", "Suzanne Collins", 2008},
            {"En llamas", "Suzanne Collins", 2009},
            {"Sinsajo", "Suzanne Collins", 2010}
        };
        for (auto& libro : iniciales) {
            agregarLibro(libro);
        }
    }
};

// Función principal: menú interactivo
int main() {
    Biblioteca miBiblioteca;
    int opcion = 0;

    // Ahora primero cargo cualquier archivo existente
    std::ifstream archivo("biblioteca.txt");
    bool existeArchivo = archivo.good();
    archivo.close();

    if (existeArchivo) {
        miBiblioteca.cargarDesdeArchivo("biblioteca.txt");
    }

    // Siempre inicializo los libros iniciales, no se duplicarán
    miBiblioteca.inicializarLibros();

    while (opcion != 5) {
        std::cout << "\n--- BIBLIOTECA DIGITAL ---" << std::endl;
        std::cout << "1. Añadir libro" << std::endl;
        std::cout << "2. Mostrar inventario" << std::endl;
        std::cout << "3. Prestar libro" << std::endl;
        std::cout << "4. Devolver libro" << std::endl;
        std::cout << "5. Salir" << std::endl;
        std::cout << "Seleccione una opcion: ";
        std::cin >> opcion;
        std::cin.ignore(); 

        switch(opcion) {
            case 1: {
                Libro nuevo;
                std::cout << "Titulo: ";
                std::getline(std::cin, nuevo.titulo);
                std::cout << "Autor: ";
                std::getline(std::cin, nuevo.autor);
                std::cout << "Año de publicacion: ";
                std::cin >> nuevo.anioPublicacion;
                std::cin.ignore();
                miBiblioteca.agregarLibro(nuevo);
                break;
            }
            case 2:
                miBiblioteca.mostrarInventario();
                break;
            case 3: {
                std::string titulo;
                std::cout << "Titulo del libro a prestar: ";
                std::getline(std::cin, titulo);
                miBiblioteca.prestarLibro(titulo);
                break;
            }
            case 4: {
                std::string titulo;
                std::cout << "Titulo del libro a devolver: ";
                std::getline(std::cin, titulo);
                miBiblioteca.devolverLibro(titulo);
                break;
            }
            case 5:
                std::cout << "Guardando datos y saliendo..." << std::endl;
                miBiblioteca.guardarEnArchivo("biblioteca.txt");
                break;
            default:
                std::cout << "Opcion invalida." << std::endl;
        }
    }

    return 0;
}
