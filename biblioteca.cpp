#include <iostream>
#include <string>
#include <vector>
#include <sstream>

// --- Definición de la clase Libro (mejorada) ---
class Libro {
    // ... Implementar aquí ...
    public:
    std::string titulo;
    std::string autor;
    int anioPublicacion;
    bool disponible = true;
    
    void mostrarDetalles(){
        
        std::cout<<"--------------------------"<< std::endl;
        std::cout<<"Titulo: "<<titulo<<std::endl;
        std::cout<<"Autor: "<<autor<<std::endl;
        std::cout<<"Anio: "<<anioPublicacion<<std::endl;
        std::string estaDisponible = (disponible==true) ? "Si":"No";
        std::cout<<"Esta disponible: "<<estaDisponible<<std::endl;
    }
};


// --- Definición de la clase Biblioteca ---
class Biblioteca {
private:
    std::vector<Libro> coleccion;
public:
    void agregarLibro(const Libro& nuevoLibro){  
        coleccion.push_back(nuevoLibro);
    }
    void mostrarInventario(){
        std::cout<<"Inventario de la biblioteca: "<<std::endl;
        for (auto& libro : coleccion){
            libro.mostrarDetalles();
        }
    }

    Libro* buscarLibro(const std::string& tituloBuscado){
        for (auto& libro : coleccion)
            if (libro.titulo == tituloBuscado){
                return &libro;
            }
    return nullptr;
    }
    void prestarLibro(const std::string& tituloPrestamo){
        Libro * busqueda;
        busqueda = buscarLibro(tituloPrestamo);
        if (busqueda==nullptr){
            std::cout<<"El libro no existe";
        }
        else{
            if (busqueda->disponible == true){
                std::cout <<"Aqui tienes el libro solicitado"<<std::endl;
                busqueda->disponible = false;
            }
            else if (busqueda->disponible == false){
                std::cout <<"Libro no disponible en este momento";
            }
        }
        }
    void devolverLibro(const std::string& tituloDevolucion){
        Libro * busqueda;
        busqueda = buscarLibro(tituloDevolucion);
        if (busqueda == nullptr){
            std::cout<<"Este libro no es propiedad de la biblioteca"<<std::endl;
        }
        else{
            if (busqueda->disponible == false){
                std::cout<<"Gracias por tu devolucion"<<std::endl;
                busqueda->disponible = true;
            }
            else if (busqueda->disponible == true){
                std::cout<<"Ya esta en el inventario"<<std::endl;
            } 
        }
    }  
};


// --- Función Principal con el Menú ---
int main() {
    Biblioteca miBiblioteca;
    int opcion = 0;

    // Agregar algunos libros de ejemplo para empezar
    Libro libroInicial;
    libroInicial.titulo = "El Hobbit";
    libroInicial.autor = "J.R.R. Tolkien";
    libroInicial.anioPublicacion = 1937;
    miBiblioteca.agregarLibro(libroInicial);

    while (opcion != 5) {
        std::cout << "\n--- BIBLIOTECA DIGITAL ---" << std::endl;
        std::cout << "1. Anadir libro" << std::endl;
        std::cout << "2. Mostrar inventario" << std::endl;
        std::cout << "3. Prestar libro" << std::endl;
        std::cout << "4. Devolver libro" << std::endl;
        std::cout << "5. Salir" << std::endl;
        std::cout << "Seleccione una opcion: ";
        std::cin >> opcion;
        
        // Limpiar el buffer de entrada para futuras lecturas de texto
        std::cin.ignore();

        // Usar un switch o if-else para manejar la opción del usuario
        // ... Lógica del menú aquí ...
        switch (opcion){
            case 1:{

            Libro nuevoLibro;
            
            std::cout << "Titulo del nuevo libro: ";
            std::getline(std::cin, nuevoLibro.titulo);
            
            std::cout << "Autor del nuevo libro: ";
            std::getline(std::cin, nuevoLibro.autor);
            
            std::cout << "Año de publicación: ";
            std::string anio;
            std::getline(std::cin, anio);
            std::stringstream ss(anio);
            ss >> nuevoLibro.anioPublicacion;
            
            miBiblioteca.agregarLibro(nuevoLibro);
            break;
            }
            case 2:
            miBiblioteca.mostrarInventario();
            break;
            case 3:{
                std::string prestar;
                std::getline(std::cin, prestar);
                miBiblioteca.prestarLibro(prestar);
                break;
            }
            case 4:{
                std::string devolver;
                std::getline(std::cin, devolver);
                miBiblioteca.devolverLibro(devolver);
                break;
            }
            case 5:
            break;
            
            default:
            std::cout<<"Opcion no valida"<<std::endl;
            break;
        }
    }

    return 0;
}