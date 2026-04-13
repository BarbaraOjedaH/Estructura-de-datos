#include <fstream> 
#include <iostream> 
#include <cstring> 

using namespace std;

struct Pelicula {
    string nombre;
    string director;
    float rating;
};

struct lNodo {
    Pelicula* val;
    lNodo* sig;
};

class Director {
private:
    lNodo* head;
    lNodo* curr;
    lNodo* tail;
    size_t size;
    string nombre_director; 
    float rating_promedio;
public:
    Director();
    /*
    constructor Director
    RESUMEN: Se encarga de inicializar los parámetros de la parte privada de la clase Director para ser utilizados evntualmente.
    INPUT: ---
    RETURNS: ---
    */
    ~Director();
    /*
    destructor Director
    RESUMEN: Libera la memoria asignada para la lista de peliculas de un director.
    INPUT: ---
    RETURNS: ---
    */
    void agregar_pelicula(Pelicula* pelicula);
    /*
    agregar_pelicula
    RESUMEN: Agrega una nueva pelicula a la lista de peliculas del director.
    INPUT: Recibe un puntero a la película a agregar.
    RETURNS: ---
    */
    void ordenar();
    /*
    ordenar
    RESUMEN: Ordena la lista de peliculas en orden alfabético.
    INPUT: ---
    RETURNS: ---
    */
    void calcular_rating_promedio();
    /*
    calcular_rating_promedio
    RESUMEN: Calcula el rating promedio de las peliculas del director.
    INPUT: ---
    RETURNS: ---
    */
    void mostrar_peliculas();
    /*
    mostrar_peliculas
    RESUMEN: Muestra la lista de películas del director.
    INPUT: ---
    RETURNS: ---
    */
    void set_director(string director);
    /*
    set_director
    RESUMEN: Asigna el nombre del directo a la variable definida en el private "nombre_director".
    INPUT: Recibe un string con el nombre del director.
    RETURNS: ---
    */
    string get_director();
    /*
    get_director
    RESUMEN: Obtiene el nombre del director asignado a la variable en el private para poder ser utilizado fuera de este.
    INPUT: ---
    RETURNS: Retorna un string con el nombre del director.
    */
    float get_rating();
    /*
    get_rating
    RESUMEN: Entrega el rating promedio del director para poder ser utilizado fuera de la clase.
    INPUT: ---
    RETURNS: Retorna el rating promedio del director.
    */
    lNodo* get_head();
    /*
    get_head
    RESUMEN: Retorna la cabeza de la lista de peliculas del director para poder ser utilizada fuera de la clase.
    INPUT: ---
    RETURNS: Puntero a la cabeza de la lista de películas.
    */
};

Director::Director(){
    head = nullptr;
    tail = nullptr;
    size = 0;
    nombre_director = "";
    rating_promedio = 0.0;
}


Director::~Director(){
    lNodo* temp;
    while (head != nullptr){
        temp = head;
        head = head->sig;
        delete temp->val;
        delete temp;
    }
    tail = nullptr;
    size = 0;
}


void Director::agregar_pelicula(Pelicula* pelicula){
    lNodo* nuevo = new lNodo;
    nuevo->val = pelicula;
    nuevo->sig = nullptr;
    if(head == nullptr){
        head = tail = nuevo;
        nombre_director = pelicula->director; 
    } 
    else{
        tail->sig = nuevo;
        tail = nuevo;
    }
    size++;
    calcular_rating_promedio();
}


void Director::ordenar() {
    if (size == 1) return;
    
    lNodo* curr = head;
    while (curr != nullptr) {
        lNodo* menor = curr;
        lNodo* iterador = curr->sig;

        while (iterador != nullptr) {
            if (iterador->val->nombre < menor->val->nombre) {
                menor = iterador;
            }
            iterador = iterador->sig;
        }

        if (menor != curr) {
            Pelicula* temp = curr->val;
            curr->val = menor->val;
            menor->val = temp;
        }

        curr = curr->sig;
    }
}


void Director::calcular_rating_promedio(){
    float total_rating = 0;
    lNodo* current = head;
    while(current != nullptr){
        total_rating += current->val->rating;
        current = current->sig;
    }
    if(size > 0){
        rating_promedio = total_rating / size;
    }
}


void Director::mostrar_peliculas(){
    curr = head;
    while(curr != nullptr){
        cout << curr->val->nombre << " / " << curr->val->rating << endl;
        curr = curr->sig;
    }
}


void Director::set_director(string director){
    nombre_director = director;
}


string Director::get_director(){
    return nombre_director;
}


float Director::get_rating(){
    return rating_promedio;
}


lNodo* Director::get_head(){ 
    return head; 
}


class Arboles{
private:
    struct aNodo{ 
        Director* val;
        aNodo* izq;
        aNodo* der;
    };
    aNodo* root_1;
    aNodo* root_2;
    size_t size_1;
    size_t size_2;

public:
    Arboles();
    /*
    constructor Arboles
    RESUMEN: Inicializa los atributos de la clase Arboles.
    INPUT: ---
    RETURNS: ---
    */
    ~Arboles();
    /*
    destructor Arboles
    RESUMEN: Libera la memoria asignada para los nodos de cada árbol.
    INPUT: ---
    RETURNS: ---
    */
    void clear1();
    /*
    clear1
    RESUMEN: Limpia el arbol 1 (arbol ordenado alfabeticamente segun el nombre de los directores) y reinicia el tamaño.
    INPUT: ---
    RETURNS: ---
    */
    void clearHelp1(aNodo* nodo);
    /*
    clearHelp1
    RESUMEN: Libera recursivamente la memoria del arbol 1 (arbol ordenado alfabeticamente segun los nombres de los directores)
    INPUT: Recibe un dato de tipo aNodo que corresponde al nodo actual del árbol.
    RETURNS: ---
    */
    void clear2();
    /*
    clear2
    RESUMEN: Limpia el segundo arbol (arbol ordenado segun el rating promedio de los directores) y reinicia el tamaño.
    INPUT: ---
    RETURNS: ---
    */
    void clearHelp2(aNodo* nodo);
    /*
    clearHelp2
    RESUMEN: Libera recursivamente la memoria del arbol 2 (arbol ordenado segun el rating promedio de los directores).
    INPUT: Recibe un dato de tipo aNodo que corresponde al nodo actual del árbol.
    RETURNS: ---
    */
    void insertar_pelicula(Pelicula* pelicula);
    /*
    insertar_pelicula
    RESUMEN: Inserta una película en el árbol 1 en el nodo del director al que corresponda.
    INPUT: Recibe un puntero a la pelicula a insertar.
    RETURNS: ---
    */
    void insertar_pelicula_help(aNodo* nodo, Pelicula* pelicula);
    /*
    insertar_pelicula_help
    RESUMEN: Inserta recursivamente las peliculas en el arbol 1 en su nodo correspondiente llamando a la funcion agregar pelicula de la clase director.
    INPUT: Recibe un dato de tipo aNodo correspondiente al nodo actual y un puntero a la pelicula que se quiere insertar.
    RETURNS: ---
    */
    void copiar_arbol();
    /*
    copiar_arbol
    RESUMEN: Copia el arbol 1 inicialmente ordenado en orden alfabetico a un arbol 2 pero ahora ordenado segun el rating promedio de cada director.
    INPUT: ---
    RETURNS: ---
    */
    void copiar_arbol_help(aNodo* nodo);
    /*
    copiar_arbol_help
    RESUMEN: Copia recursivamente cada nodo del primer arbol en el segundo pero ahora ordenado segun el rating promedio de cada director.
    INPUT: Recibe un dato de tipo aNodo que corresponde al nodo actual del arbol.
    RETURNS: ---
    */
    void insertar_por_rating(Director* director);
    /*
    insertar_por_rating
    RESUMEN: Inserta un director en el segundo arbol basado en su rating promedio
    INPUT: Recibe un puntero al director a insertar.
    RETURNS: ---
    */
    Director* buscar_director(string director);
    /*
    buscar_director
    RESUMEN: Busca un director en el arbol 1 y retorna un listado con sus peliculas.
    INPUT: Recibe el nombre del director que se quiere buscar en el arbol.
    RETURNS: Retorna un puntero al director si es que lo encuentra en el arbol y si no retorna nullptr.
    */
    Pelicula* buscar_pelicula(string pelicula);
    /*
    buscar_pelicula
    RESUMEN: Busca una pelicula en el primer arbol y la retorna.
    INPUT: Recibe el nombre de la pelicula que se quiere buscar
    RETURNS: Retorna un punto a la pelicula si es que la encuentra y si no retorna nullptr.
    */
    void mejores_directores(int n);
    /*
    mejores_directores
    RESUMEN: Muestra los n mejores directores basados en su rating recorriendo el segundo arbol en indorden.
    INPUT: Recibe un entero n que corrponde a la cantidad de directores a mostrar.
    RETURNS: ---
    */
    void peores_directores(int n);
    /*
    peores_directores
    RESUMEN: Muestra los n peores directores basados en su rating recorriendo el segundo arbol en indorden.
    INPUT: Recibe un entero n que corrponde a la cantidad de directores a mostrar.
    RETURNS: ---
    */
    Pelicula* buscar_pelicula_help(aNodo* nodo, string nombre);
    /*
    buscar_pelicula_help
    RESUMEN: Busca recursivamente una pelicula en el arbol1.
    INPUT: Recibe un dato de tipo aNodo que corresponde al nodo actual y el nombre de la pelicula que se quiere buscar.
    RETURNS: Retorna un punto a la pelicula si es que la encuentra y si no retorna nullptr.
    */
    void inOrden(aNodo* nodo, int& contador, int n, bool mejores);
    /*
    inOrden
    RESUMEN: Recorre el segundo arbol en inorden segun el criterio de mejores o peores directores.
    INPUT: Recibe un dato de tipo aNodo que corresponde al nodo actual, un contador de directores, la cantida de directores a mostrar y booleano que indicará si es que se muestra a los mejores (true) o a los peores (false) directores.
    RETURNS: ---
    */
};


Arboles::Arboles(){
    root_1 = nullptr;
    size_1 = 0;
    root_2 = nullptr;
    size_2 = 0;
}


Arboles::~Arboles(){
    clear1();
    clear2();
    delete root_1;
    delete root_2;
}


void Arboles::clear1(){
    clearHelp1(root_1);
    size_1 = 0;
    root_1 = nullptr;
}


void Arboles::clearHelp1(aNodo* nodo){
    if (nodo == nullptr) return;
    clearHelp1(nodo->izq);
    clearHelp1(nodo->der);
    delete nodo->val;
    delete nodo;
}


void Arboles::clear2(){
    clearHelp2(root_2);
    size_2 = 0;
    root_2 = nullptr;
}


void Arboles::clearHelp2(aNodo* nodo){
    if (nodo == nullptr) return;
    clearHelp2(nodo->izq);
    clearHelp2(nodo->der);
    delete nodo->val;
    delete nodo;
}


void Arboles::insertar_pelicula(Pelicula* pelicula){
    if(root_1 == nullptr){
        root_1 = new aNodo;
        root_1->val = new Director();
        root_1->val->agregar_pelicula(pelicula);
        root_1->izq = nullptr;
        root_1->der = nullptr;
        size_1++;
        return;
    }
    else{
        insertar_pelicula_help(root_1, pelicula);
    }
}


void Arboles::insertar_pelicula_help(aNodo* nodo, Pelicula* pelicula){
    if(pelicula->director < nodo->val->get_director()){
        if(nodo->izq == nullptr){
            nodo->izq = new aNodo;
            nodo->izq->val = new Director();
            nodo->izq->val->agregar_pelicula(pelicula);
            nodo->izq->izq = nullptr;
            nodo->izq->der = nullptr;
        }
        else {
            insertar_pelicula_help(nodo->izq, pelicula);
        }
    }
    else if(pelicula->director > nodo->val->get_director()){
        if(nodo->der == nullptr){
            nodo->der = new aNodo;
            nodo->der->val = new Director();
            nodo->der->val->agregar_pelicula(pelicula);
            nodo->der->izq = nullptr;
            nodo->der->der = nullptr;
        }
        else {
            insertar_pelicula_help(nodo->der, pelicula);
        }
    }
    else{
        nodo->val->agregar_pelicula(pelicula);
    }
}


void Arboles::copiar_arbol(){
    clear2();
    copiar_arbol_help(root_1);
}


void Arboles::copiar_arbol_help(aNodo* nodo){
    if (nodo == nullptr) return;
    insertar_por_rating(nodo->val);
    copiar_arbol_help(nodo->izq);
    copiar_arbol_help(nodo->der);
}


void Arboles::insertar_por_rating(Director* director){
    aNodo** curr = &root_2;
    while(*curr){
        if(director->get_rating() < (*curr)->val->get_rating()){
            curr = &(*curr)->izq;
        } 
        else{
            curr = &(*curr)->der;
        }
    }
    *curr = new aNodo{director,nullptr,nullptr};
    size_2++;
}


Director* Arboles::buscar_director(string director){
    aNodo* curr = root_1;
    while(curr != nullptr){
        if(director < curr->val->get_director()){
            curr = curr->izq;
        } 
        else if(director > curr->val->get_director()){
            curr = curr->der;
        } 
        else{
            return curr->val;
        }
    }
    return nullptr;
}


Pelicula* Arboles::buscar_pelicula(string nombre){
    return buscar_pelicula_help(root_1,nombre);
}


Pelicula* Arboles::buscar_pelicula_help(aNodo* nodo, string nombre){
    if(nodo == nullptr) return nullptr;
    Pelicula* encontrada = buscar_pelicula_help(nodo->izq, nombre);
    if(encontrada != nullptr) return encontrada;    
    Director* director = nodo->val;
    lNodo* nodito = director->get_head();
    while(nodito != nullptr){
        if(nodito->val->nombre == nombre){
            return nodito->val;
        }
        nodito = nodito->sig;
    }
    return buscar_pelicula_help(nodo->der, nombre);
}
 

void Arboles::mejores_directores(int n){
    copiar_arbol();
    int contador = 0;
    inOrden(root_2, contador, n, true);
}


void Arboles::peores_directores(int n){
    copiar_arbol();
    int contador = 0;
    inOrden(root_2, contador, n, false);
}


void Arboles::inOrden(aNodo* nodo, int& contador, int n, bool mejores){
    if (nodo == nullptr || contador >= n) return;
    if (mejores){
        inOrden(nodo->der, contador, n, mejores);
    }
    else{
        inOrden(nodo->izq, contador, n, mejores);
    }
    if(contador < n){
        cout << "(" << contador + 1 << ") " << nodo->val->get_director() << endl;
        contador++;
    }
    if (mejores){
        inOrden(nodo->izq, contador, n, mejores);
    }
    else{
        inOrden(nodo->der, contador, n, mejores);
    }
}


Pelicula* leer_archivo(string nombre_archivo, Arboles& arbol){
    ifstream archivo(nombre_archivo);
    if(!archivo){
        cout << "No se puede abrir el archivo." << endl;
        return nullptr;
    }
    string linea;
    getline(archivo, linea);
    int cant_peliculas = stoi(linea);
    for(int i = 0; i < cant_peliculas; ++i){
        getline(archivo, linea);
        unsigned int pos1 = linea.find(';');
        unsigned int pos2 = linea.find(';', pos1 + 1);
        Pelicula* pelicula = new Pelicula;
        pelicula->nombre = linea.substr(0, pos1);
        pelicula->director = linea.substr(pos1 + 1, pos2 - pos1 - 1);
        pelicula->rating = stof(linea.substr(pos2 + 1));
        arbol.insertar_pelicula(pelicula);
    }
    archivo.close();
    return nullptr;
}

int main(){
    Arboles arbol;
    Director dir;
    leer_archivo("Peliculas.txt", arbol);
    string comando, parametro;
    while(true){
        cin >> comando;
        if(comando == "sd"){
            cin.ignore();
            getline(cin, parametro);
            Director* director = arbol.buscar_director(parametro);
            if (director){
                director->ordenar();
                director->mostrar_peliculas();
            }
            else{
                cout << "Director no encontrado." << endl;
            }
        } 
        else if(comando == "sm"){
            cin.ignore();
            getline(cin, parametro);
            Pelicula* pelicula = arbol.buscar_pelicula(parametro);
            if (pelicula){
                cout << pelicula->nombre << " / " << pelicula->director << " / " << pelicula->rating << endl;
            }
            else{
                cout << "Pelicula no encontrada." << endl;
            }
        } 
        else if(comando == "br"){
            int n;
            cin >> n;
            arbol.mejores_directores(n);
        } 
        else if(comando == "wr"){
            int n;
            cin >> n;
            arbol.peores_directores(n);
        } 
        else if(comando == "e"){
            break;
        }
    }
    return 0;

}
