#include <iostream>
#include <cstring>
#include <fstream>
#include <cmath>

#define P 3
#define VACIA -1

using namespace std;

struct Plato {
    string nombre;
    int precio;
};

class Pedido {
private:
    Plato* platos;
    bool servir;
    int id;
    size_t cant_platos;
public:
    Pedido();
    ~Pedido();
    void agregar_plato(Plato* plato);
    int precio_total() const;

    int get_cant_platos() const; // Se marcó como const
    void set_tipo(bool tipo);
    bool get_tipo() const;       // Se marcó como const
    void set_id(int ide);
    int get_id() const;          // Se marcó como const
    void pagarPedido() const;    // Se marcó como const
};

Pedido::Pedido() {
    platos = new Plato[25];
    servir = true;
    cant_platos = 0;
}

Pedido::~Pedido() {
    delete[] platos;
}

void Pedido::agregar_plato(Plato* plato) {
    platos[cant_platos].nombre = plato->nombre;
    platos[cant_platos].precio = plato->precio;
    cant_platos++;
}

int Pedido::precio_total() const {
    int precioTotal = 0;
    for (size_t i = 0; i < cant_platos; i++) {
        precioTotal += platos[i].precio;
    }
    cout<<precioTotal<<endl;
    return precioTotal;
}

void Pedido::pagarPedido() const {
    int total = this->precio_total();
    int propina = total * 0.1;
    int totalConPropina = total + propina;

    for (size_t i = 0; i < cant_platos; i++) {
        cout << platos[i].nombre << " - " << platos[i].precio << endl;
    }
    cout << "Total: " << total << endl;
    cout << "Propina: " << propina << endl;
    cout << "Total + Propina: " << totalConPropina << endl;
}


int Pedido::get_cant_platos() const {
    return cant_platos;
}

void Pedido::set_tipo(bool tipo) {
    servir = tipo;
}

bool Pedido::get_tipo() const {
    return servir;
}

void Pedido::set_id(int ide) {
    id = ide;
}

int Pedido::get_id() const {
    return id;
}

class Registro {
private:
    Pedido* pedidos;
    size_t size;
    int ocupados;
    float factorCarga;
    void ajustar_arreglo();
    int ganancias;
public:
    Registro();
    ~Registro();
    void agregar_pedido(const Pedido& pedido); // Cambio: Pedido es const
    Pedido* get_pedido(int id, bool tipo);
    Pedido* eliminar_pedido(int id, bool tipo);

    int h(const Pedido& pedido) const;  // Cambio: Pedido es const
    int h2(const Pedido& pedido) const; // Cambio: Pedido es const
    int p(const Pedido& pedido, int i) const; // Cambio: Pedido es const
    float get_factorCarga() const;      // Se marcó como const
};

Registro::Registro() {
    size = 10; //PEDIR POR CONSOLAAAA
    pedidos = new Pedido[size];
    ocupados = 0;
    factorCarga = 0;

    for (size_t i = 0; i < size; i++) {
        pedidos[i].set_id(VACIA); // Inicializa todos los IDs a VACIA
    }
}

Registro::~Registro() {
    delete[] pedidos;
}

void Registro::ajustar_arreglo() {
    size_t nuevo_tamaño = size * 1.5;
    Pedido* arr_extendido = new Pedido[nuevo_tamaño];

    for (size_t i = 0; i < nuevo_tamaño; i++) {
        arr_extendido[i].set_id(VACIA);
    }

    for (size_t i = 0; i < size; i++) {
        if (pedidos[i].get_id() != VACIA) {
            Pedido pedidito = pedidos[i];
            int pos = h(pedidito);
            int j = 0;
            while (arr_extendido[pos].get_id() != VACIA) {
                pos = (pos + p(pedidito, j++)) % nuevo_tamaño;
            }
            arr_extendido[pos] = pedidito;
        }
    }
    delete[] pedidos;
    size = nuevo_tamaño;
    pedidos = arr_extendido;
    factorCarga = float(ocupados) / size;
}

int Registro::h(const Pedido& pedido) const {
    return pedido.get_id() % P;
}

int Registro::h2(const Pedido& pedido) const {
    return 1 + (pedido.get_id() % (P - 1));
}

int Registro::p(const Pedido& pedido, int i) const {
    return i * h2(pedido);
}

void Registro::agregar_pedido(const Pedido& pedido) {
    if (factorCarga > 0.8) {
        ajustar_arreglo();
    }
    int inicio = h(pedido);
    int pos = inicio;
    int i = 0;
    while (pedidos[pos].get_id() != VACIA && pedidos[pos].get_id() != pedido.get_id()) {
        i++;
        pos = (inicio + p(pedido, i)) % size;
        if (i >= size) {
            return;
        }
    }

    if (pedidos[pos].get_id() == pedido.get_id()) {
        return;
    }
    
    pedidos[pos] = pedido;
    ocupados++;
    

    factorCarga = float(ocupados) / size;
}

float Registro::get_factorCarga() const {
    return factorCarga;
}

Pedido* Registro::get_pedido(int id, bool tipo){
    for(size_t i = 0; i < size; i++){
        if(pedidos[i].get_id() == id && pedidos[i].get_tipo() == tipo){
            return &pedidos[i];
        }
    }
    return nullptr;
}

int main() {
    ifstream archivo;
    archivo.open("Menu.txt");
    if (!archivo.is_open()) {
        cout << "No se pudo abrir el archivo" << endl;
        exit(1);
    }

    int num_platos;
    archivo >> num_platos;

    string temp;
    getline(archivo, temp);

    Plato* platitos = new Plato[num_platos];
    string linea;

    for (int i = 0; i < num_platos; ++i) {
        getline(archivo, linea);
        int pos = linea.find('-');
        platitos[i].nombre = linea.substr(0, pos);
        platitos[i].precio = stoi(linea.substr(pos + 1));
    }
    archivo.close();

    Registro registro;
    int contador_id = 1;

    while (true) {
        string comando;
        cin >> comando;
        Pedido pedido;

        if (comando == "registrar") {
            string tipo;
            bool t = true;
            int id = 0;
            cin >> tipo;

            if (tipo[0] == 'l') {
                id = contador_id++;
                t = false;
                pedido.set_tipo(t);
            } else {
                cin >> id;
                pedido.set_tipo(t);
            }
            pedido.set_id(id);

            bool flag = true;
            while (flag) {
                string comando_registro;
                cin >> comando_registro;
                if (comando_registro == "agregar") {
                    string nombre_plato;
                    getline(cin, nombre_plato);
                    for (int i = 0; i < num_platos; i++) {
                        if (platitos[i].nombre == nombre_plato) {
                            pedido.agregar_plato(&platitos[i]);
                            break;
                        }
                    }
                } else if (comando_registro == "pedir") {
                    registro.agregar_pedido(pedido);
                    cout << tipo << " " << id << " Registrado" << endl;
                    flag = false;
                }
            }           
        }

        if (comando == "pagar") {
            string tipo_pagar;
            cin >> tipo_pagar;
            int id_pagar;
            cin >> id_pagar;
            bool tipo2 = (tipo_pagar == "mesa");

            Pedido* pedidoPagar = registro.get_pedido(id_pagar, tipo2);

            // Verificar si se encontró el pedido
            if (pedidoPagar == nullptr) {
                cout << "Error: No se encontró un pedido con ID " << id_pagar << " para " 
                    << (tipo2 ? "mesa" : "llevar") << "." << endl;
                continue;
            }

            // Imprimir detalles del pedido y total con propina
            pedidoPagar->pagarPedido();

            // Mostrar el factor de carga actual
            cout << "Factor de carga: " << registro.get_factorCarga() << endl;
        }


        if (comando == "cerrar") {
            break;
        }
    }

    delete[] platitos;
    return 0;
}



/*
#include <iostream>
#include <cstring> 
#include <fstream>
#include <cmath>

#define P 3
#define VACIA -1

using namespace std;

struct Plato{
    string nombre;
    int precio;
};

class Pedido{
    private:
        Plato* platos;
        bool servir;
        int id;
        size_t cant_platos;
    public:
        Pedido();
        ~Pedido();
        void agregar_plato(Plato* plato);
        int precio_total();

        int get_cant_platos();
        void set_tipo(bool tipo);
        bool get_tipo();
        void set_id(int ide);
        int get_id();
        void pagarPedido(Pedido* pedido);
};

Pedido::Pedido(){
    platos = new Plato[25];
    servir = true;
    cant_platos = 0;
}

Pedido::~Pedido(){
    delete[] platos;
}

void Pedido::agregar_plato(Plato* plato){
    platos[cant_platos].nombre = plato->nombre;
    platos[cant_platos].precio = plato->precio;
    cant_platos++;

    //cout << plato->nombre << " " << plato->precio << endl;
}

int Pedido::precio_total(){
    int precioTotal = 0;
    for(size_t i = 0; i < cant_platos; i++){
        precioTotal+=platos[i].precio;
    }
    return precioTotal;
}

void Pedido::pagarPedido(Pedido* pedido){
    int propina = pedido->precio_total() * 0.1;
    int totalConPropina = pedido->precio_total() + propina;
    for(size_t i = 0; i < cant_platos; i++){
        cout<< platos[i].nombre << " - " << platos[i].precio << endl;
    }
    cout << "Total: " << pedido->precio_total();
    cout << "Propina: " << propina;
    cout << "Total + Propina: " << totalConPropina;
}

int Pedido::get_cant_platos(){
    return cant_platos;
}

void Pedido::set_tipo(bool tipo){
    servir = tipo;
}

bool Pedido::get_tipo(){
    return servir;
}

void Pedido::set_id(int ide){
    id = ide;
}

int Pedido::get_id(){
    return id;
}

class Registro{
    private:
        Pedido* pedidos;
        size_t size;
        int ocupados;
        float factorCarga;
        void ajustar_arreglo();
        //int ganancias();
    public:
        Registro();
        ~Registro();
        void agregar_pedido(Pedido* pedido);
        Pedido* get_pedido(int id, bool tipo);
        //Pedido* eliminar_pedido(int id, bool tipo);

        int h(Pedido* pedido);
        int h2(Pedido* pedido);
        int p(Pedido* pedido, int i);
        float get_factorCarga();
};

Registro::Registro(){
    size = 10;
    pedidos = new Pedido[size];
    
    ocupados = 0;
    factorCarga = 0;
}

Registro::~Registro(){
    //ARREGLAR PARA QUE ELIMINE CADA PEDIDO DEL ARREGLO PEDIDOS
    delete[] pedidos;
}

void Registro::ajustar_arreglo(){
    size_t tamaño = size*1.5;
    Pedido* arr_extendido = new Pedido[tamaño];

    for(size_t i = 0; i < tamaño; i++){
        arr_extendido[i].set_id(VACIA);
    }

    for(size_t i = 0; i < size; i++){
        if(pedidos[i].get_id() != VACIA){
            Pedido pedidito = pedidos[i];
            int pos = h(&pedidito);
            int j = 0;
            while(arr_extendido[pos].get_id()!=VACIA){
                pos = pos+p(&pedidito, j++) % tamaño;
            }
            arr_extendido[pos] = pedidito;
        }
    }
    delete[] pedidos;
    size = tamaño;
    pedidos = arr_extendido;
    factorCarga = ocupados/tamaño;
}

int Registro::h(Pedido* pedido) {
    return pedido->get_id() % P;
}

int Registro::h2(Pedido* pedido) {
    return 1 + (pedido->get_id() % (P - 1));
}

int Registro::p(Pedido* pedido, int i) {
    return i * h2(pedido);
}

void Registro::agregar_pedido(Pedido* pedido){
    if(factorCarga > 0.8){
        ajustar_arreglo();
    }
    int inicio = h(pedido);    
    int pos = inicio;
    int i = 0;
    while(pedidos[pos].get_id() != VACIA && pedidos[pos].get_id() != pedido->get_id()) {
        i++;
        pos = (inicio + p(pedido, i)) % size;
        if(i >= size){
            return;
        }
    }

    if (pedidos[pos].get_id() == pedido->get_id()) {
        return;
    } 
    else {
        pedidos[pos] = *pedido;
        ocupados++;
    }

    /*
    for(int i = 0; i < size; i++){
        if(pedidos[pos].get_id() != VACIA){
            ocupados++;
        }
    }
    
    factorCarga = ocupados/size;
}

float Registro::get_factorCarga(){
    return factorCarga;
}


int main(){
    ifstream archivo;
    archivo.open("Menu.txt");
    if(!archivo.is_open()){
        cout<<"No se pudo abrir";
        exit(1);
    }

    int num_platos;
    archivo >> num_platos;

    string temp;
    getline(archivo, temp);

    Plato* platitos = new Plato[num_platos];
    string linea;

    for(int i = 0; i < num_platos; ++i){
        getline(archivo,linea);
        int pos = linea.find('-');
        platitos[i].nombre = linea.substr(0, pos);
        platitos[i].precio = stoi(linea.substr(pos+1));
    }
    archivo.close();


    Registro registro;
    int contador_id = 1;

    while(true){
        string comando;
        cin >> comando;
        
        if(comando == "registrar"){
            string tipo;
            bool t = true;
            int id = 0;
            cin >> tipo;   
            Pedido pedido;

            if(tipo[0]=='l'){
                id = contador_id++;
                t = false;
                pedido.set_tipo(t);
            }
            else{
                cin >> id;
                pedido.set_tipo(t);
            }      
            pedido.set_id(id);      
            
            bool flag = true;
            bool plato_agregado = false;
            while(flag){
                string comando_registro;
                cin >> comando_registro;
                if(comando_registro == "agregar"){
                    string nombre_plato;
                    //cin.ignore();
                    getline(cin, nombre_plato);
                    bool plato_encontrado = false;
                    for(int i = 0; i < num_platos; i++){
                        if(platitos[i].nombre == nombre_plato){
                            pedido.agregar_plato(&platitos[i]);
                            plato_encontrado = true;
                            plato_agregado = true;
                            break;
                        }
                    }
                }
                else if(comando_registro == "pedir"){
                    registro.agregar_pedido(&pedido);
                    cout << tipo << " " << id << " Registrado" << endl;
                    flag = false;             
                }       
                if(comando == "pagar"){
                    string tipo_pagar;
                    cin >> tipo_pagar;
                    int id_pagar;
                    cin >> id_pagar;            
                    bool tipo2 = true;
                    if(tipo_pagar == "mesa"){
                        tipo2;
                    }
                    else{
                        tipo2 = false;
                    }
                    pedido.set_id(id_pagar);
                    pedido.set_tipo(tipo2);
                    pedido.pagarPedido(&pedido);
                    cout << registro.get_factorCarga();
                    //registro.eliminar_pedido(pedido.get_id(), pedido.get_tipo());
                }      
            }
        }
        
        
        if(comando == "cerrar"){
            break;
        }
    }

        
    return 0;    

}
*/