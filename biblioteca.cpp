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

class Usuario{
    public:
    std::string nombre;
    std::vector<Libro*> librosPrestados;

    void mostrarUsuarios(){
        std::cout<<"El usuario "<<nombre<<" ha prestado los libros: "<<std::endl;
        if (librosPrestados.empty()==true){
            std::cout<<"ninguno"<<std::endl;
        }
        else{
            for (auto& libro : librosPrestados){
                std::cout<<" --"<<libro->titulo<<std::endl;
            }
        }
    }
};

// --- Definición de la clase Biblioteca ---
class Biblioteca {
private:
    std::vector<Libro> coleccion;
    std::vector<Usuario> registro;
public:

    void agregarLibro(const Libro& nuevoLibro){
        Libro *busqueda;
        busqueda = buscarLibro(nuevoLibro.titulo);
        if (busqueda == nullptr){
            coleccion.push_back(nuevoLibro);
            std::cout<<"Libro agregado"<<std::endl;
        }
        else{
            std::cout<<"Libro duplicado"<<std::endl;
        }
       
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
            std::cout<<"El libro no existe"<<std::endl;
        }
        else{
            if (busqueda->disponible == true){
                if (prestamoUsuario(busqueda)==nullptr){
                    std::cout<<"No se puede prestar sin registrar usuario"<<std::endl;
                }
                else{
                    std::cout <<"Aqui tienes el libro solicitado"<<std::endl;
                    busqueda->disponible = false;
                }
            }
            else if (busqueda->disponible == false){
                std::cout <<"Libro no disponible en este momento"<<std::endl;
            }
        }
        }

    Usuario* buscarUsuario(const std::string& nombreBuscado){
        for (auto& user : registro){
            if (user.nombre == nombreBuscado){
                return &user;
            }
        }
        return nullptr;
        
    }

    Usuario* prestamoUsuario(Libro* tituloPrestamo){
        std::string name;
        Usuario* busqueda;
        std::cout<<"Ingresa tu usuario: ";
        std::getline(std::cin, name);
        busqueda = buscarUsuario(name);

        if (busqueda == nullptr){
            char agregar;
            std::cout<<"Usuario no existe, desea agregarlo? (Y/N)";
            std::cin>>agregar;
            std::cin.ignore();
            if (agregar == 'Y' || agregar == 'y'){
                agregarUsuario(name);
                busqueda = buscarUsuario(name);
            }
            else {
                return nullptr;
            }

        }
        std::cout<<"Libro prestado correctamente a:  "<<busqueda -> nombre<<std::endl;
        busqueda->librosPrestados.push_back(tituloPrestamo);
        return busqueda;
    }

    void agregarUsuario(const std::string &nombreAgregando){
        Usuario nuevoUsuario;
        nuevoUsuario.nombre = nombreAgregando;
        registro.push_back(nuevoUsuario);
        std::cout << "Usuario '" << nombreAgregando << "' agregado exitosamente." << std::endl;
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

    void listaUsuarios(){
        std::cout << "Usuarios registrados: " << std::endl;
        if (registro.empty()){
            std::cout << "No hay usuarios registrados." << std::endl;
        }
        else{
            for (auto& usuario : registro){
                usuario.mostrarUsuarios();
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

    while (opcion != 6) {
        std::cout << "\n--- BIBLIOTECA DIGITAL ---" << std::endl;
        std::cout << "1. Anadir libro" << std::endl;
        std::cout << "2. Mostrar inventario" << std::endl;
        std::cout << "3. Prestar libro" << std::endl;
        std::cout << "4. Devolver libro" << std::endl;
        std::cout << "5. Mostrar usuarios" << std::endl;
        std::cout << "6. Salir" << std::endl;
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
                miBiblioteca.listaUsuarios();
                break;
        
            case 6:
            break;

            default:{
            std::cout<<"Opcion no valida"<<std::endl;
            break;
            }
        }

    }
}