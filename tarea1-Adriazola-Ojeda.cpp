// Librerías usadas
#include <iostream>
#include <cmath>       
#include <cstring>
#include <fstream>

using namespace std;

/*
class Programa (Implementada en la tarea)
RESUMEN: Se encarga de cargar, almacenar y ejecutar los programas que se le indiquen mediante el archivo y la clase Interprete
INPUT: ---
RETURNS: ---
*/

class Programa {
    private:
        int largo_operaciones;              // Largo del arreglo de operaciones
        int largo_salida;                   // Largo del programa
        char * puntero_operaciones;         // Señala la posición actual la cuál se está ejecutando
        int * puntero_salida;               // Posición que se está escribiendo en la salida
        char * operaciones;                 // Puntero a un arreglo que almacena todas las operaciones de un programa
        string programita;                  // Programa que se está ejecutando
        int* salida;                        // Arreglo principal inicializado en ceros
        int* inicio_salida;                 // Puntero que indica al primer elemento del arreglo de salida
        int* fin_salida;                    // Puntero que indica al último elemento del arreglo de salida

    public:
        /*
        constructor Programa
        RESUMEN: Se encarga de inicializar los parámetros iniciales en la clase Programa (Creado como segundo constructor para evitar errores por el constructor con parámetros agregados)
        INPUT: ---
        RETURNS: ---
        */
        Programa();

        /*
        constructor Programa (Implementada en la tarea)
        RESUMEN: Se encarga de inicializar los parámetros iniciales en la clase Programa
        INPUT: 
        - int largo = Ingresa el largo del programa cargado
        RETURNS: ---
        */
        Programa(int largo);

        /*
        destructor Programa
        RESUMEN: Se encarga de terminar la clase Programa mandando a la funcion terminar_programa
        INPUT: ---
        RETURNS: ---
        */
        ~Programa();

        /*
        int setLargo_o
        RESUMEN: Se encarga de asignarle el valor a largo_operaciones estando en el apartado private
        INPUT:
        - string p = Ingresa una variable tipo string que será el programa cargado 
        RETURNS:
        - return largo_operaciones = Valor int que representa el largo del programa
        */
        int setLargo_op(string p);

        /*
        int setLargo_sl
        RESUMEN: Se encarga de asignarle el valor a largo_salida estando en el apartado private
        INPUT:
        - int tam = Ingresa una variable tipo int que será el valor máximo que puede tomar el arreglo inicial (primer número en el archivo)
        RETURNS:
        - return largo_salida = Valor int que representa el largo del arreglo inicial de ceros
        */
        int setLargo_sl(int tam);

        /*
        int setProgramita
        RESUMEN: Se encarga de asignar el el programa que se está ejecutando en el apartado private
        INPUT:
        - string p = Ingresa una variable tipo string que será el programa que se estará ejecutando en ese momento
        RETURNS:
        - return programita = Valor string que representa el programa que se estará ejecutando guardándolo en el private.
        */
        string setProgramita(string p);

        /*
        string getProgramita
        RESUMEN: Se encarga de retornar el programa que se estará ejecutando (se usa en el main)
        INPUT: ---
        RETURNS:
        - return prog = Valor string que representa el programa que se está ejecutando en el momento.
        */
        string getProgramita();

        /*
        char* setArr_op
        RESUMEN: Se encarga de crear un arreglo de cada una de las instrucciones del programa 
        INPUT: ---
        RETURNS:
        - return operaciones = arreglo de char de cada una de las operaciones del programa a realizar.
        */
        char* setArr_op();
    
        /*
        char p_op
        RESUMEN: Se encarga de retornar un puntero a cada una de las operaciones del arreglo de operaciones
        INPUT: ---
        RETURNS:
        - return *puntero_operaciones = Puntero que señala a la primera posición del arreglo de operaciones.
        */
        char p_op();

        /*
        int* setArr_salida
        RESUMEN: Se encarga de crear e inicializar el arreglo principal en ceros
        INPUT: ---
        RETURNS:
        - return salida = arreglo de ceros para cargar y ejecutar los programas
        */
        int* setArr_salida();

        /*
        int p_sl
        RESUMEN: Se encarga de mover el puntero de salida a cada una de las posiciones del arreglo inicial de ceros
        INPUT: ---
        RETURNS:
        - return *puntero_salida = Puntero que se va moviendo por el arreglo salida
        */
        int p_sl();

        /*
        void ejecutar_operador (Implementada por la tarea)
        RESUMEN: Se encarga de ir ejecutando cada una de las operaciones guardadas en el arreglo de operaciones del programa cargado
        INPUT: ---
        RETURNS: --- (Al ser una función void no retorna nada pero según la operación a realizar, es lo que se irá a ejecutar dentro de esta según la tabla dada por la tarea)
        */
        void ejecutar_operador();
        
        /*
        void mover (Implementada por la tarea)
        RESUMEN: Se encarga de mover el puntero de salida del arreglo inicial según las instrucciones que le den (< y >)
        INPUT:
        - char dir = Variable tipo char que representa el símbolo con el cual mover la posición del puntero de salida (< y >).
        RETURNS: --- (Al ser una función void no retorna nada pero depende del símbolo y la condición de lo que se ejecutará dentro de esta)
        */        
        void mover(char dir);

        /*
        void asignar (Implementada por la tarea)
        RESUMEN: Se encarga de asignarle el valor indicado al elemento en la posición indicada.
        INPUT:
        - int valor = Valor tipo int que representa un valor en el arreglo de salida
        - int* salida = Valor tipo puntero que representa al puntero que recorre el arreglo de salida
        RETURNS: ---
        */        
        void asignar(int valor , int * salida);

        /*
        char obtener (Implementada por la tarea)
        RESUMEN: Se encarga de retornar el caracter de la posición apuntada en el arreglo de salida 
        INPUT: ---
        RETURNS:
        - return caracter = char que representa el valor del caracter de lo apuntado en el arreglo de salida según la tabla asignada en la tarea
        */
        char obtener(); 

        /*
        void ejecutar (Implementada por la tarea)
        RESUMEN: Se encarga de ejecutar el programa cargado anteriormente mandándolo a ejecutar operador por cada uno de los operadores presentes en este
        INPUT: ---
        RETURNS: --- (Al ser una función void no retorna nada pero esta lee el programa si es que está cargado y se encarga de ejecutarlo)
        */
        void ejecutar(); 

        /*
        void terminar_programa (Implementada por la tarea)
        RESUMEN: Se encarga de terminar la clase Programa, borrar parámetros asignados y liberar memoria creada.
        INPUT: ---
        RETURNS: ---
        */        
        void terminar_programa();
        
        
};

Programa::Programa() : largo_operaciones(0), largo_salida(0), puntero_operaciones(nullptr), puntero_salida(nullptr), operaciones(nullptr), salida(nullptr) {}

Programa::Programa(int largo) : largo_operaciones(largo), largo_salida(0), puntero_operaciones(nullptr), puntero_salida(nullptr), operaciones(nullptr), salida(nullptr) {}

Programa::~Programa() {
    terminar_programa();
}

int Programa::setLargo_op(string p){
    largo_operaciones = p.length();            
    return largo_operaciones;
}

int Programa::setLargo_sl(int tam){
    largo_salida = tam;            
    return largo_salida;
}

string Programa::setProgramita(string p){
    programita = p;
    return programita;
}

string Programa::getProgramita(){
    string prog = programita;
    return prog;
}

char* Programa::setArr_op(){            
    operaciones = new char[largo_operaciones];
    for(int i=0; i < largo_operaciones; i++){
        operaciones[i] = programita[i];
    }
    return operaciones;
}

char Programa::p_op(){
    puntero_operaciones = operaciones;            
    return *puntero_operaciones;
}

int* Programa::setArr_salida(){
    salida = new int[largo_salida];
    for(int i = 0; i<largo_salida ; i++){
        salida[i]=0;
    }
    inicio_salida = salida;
    fin_salida = salida + largo_salida;
    return salida;
}

int Programa::p_sl(){
    puntero_salida = salida;
    return *puntero_salida;
}

void Programa::ejecutar_operador(){
    if((*puntero_operaciones) == '>' || (*puntero_operaciones) == '<'){                
        mover(*puntero_operaciones);
    }
    else if((*puntero_operaciones) == '+'){
        ++(*puntero_salida);
    }
    else if((*puntero_operaciones) == '-' ){
        --(*puntero_salida);
    }
    else if((*puntero_operaciones) == '.'){
        cout << (*puntero_salida);
    }
    else if((*puntero_operaciones) == ':'){
        cout << obtener();
    }
    else if((*puntero_operaciones) == '[' && (*puntero_salida) != 0){                
        int cont = 0;   
        while((*puntero_operaciones) != ']'){
            cont+=1;
            ++puntero_operaciones;
        }                
        char* arr = new char[cont];
        for(int i = cont; i > 0; i--){
            --puntero_operaciones;
        }
        for(int i = 0; i < cont; i++){
            ++puntero_operaciones;
            arr[i]= (*puntero_operaciones);
        }
        while((*puntero_salida) != 0){ 
            for(int i = 0; i < cont; i++){
                if(arr[i] == '>' || arr[i] == '<'){
                    *puntero_operaciones = arr[i];
                    mover(*puntero_operaciones);
                }
                else if(arr[i] == '+'){
                    ++(*puntero_salida);
                }
                else if(arr[i] == '-' ){
                    --(*puntero_salida);
                }
                else if(arr[i] == '.'){
                    cout << (*puntero_salida)<<endl;
                }
                else if(arr[i] == ':'){
                    cout << obtener();
                }                         
            }                  
        }  
        delete[] arr;           
    }  
        else if((*puntero_operaciones) == '!'){}
}

void Programa::mover(char dir){            
    if(dir == '<'){
        if(puntero_salida > inicio_salida){                    
            --puntero_salida;
        } 
        else{                    
            puntero_salida = fin_salida - 1;
        }
    } 
    else if(dir == '>'){
        if(puntero_salida < fin_salida - 1){                    
            ++puntero_salida;
        } 
        else{                    
            puntero_salida = inicio_salida;
        }
    }
}

void Programa::asignar(int valor , int * salida){     
    puntero_salida = salida;
    (*puntero_salida) = valor;      
}

char Programa::obtener(){
    char caracter;
    if(((*puntero_salida) >= 0) && ((*puntero_salida) < 72)){
        char n;
        char alfabeto[73] = " abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.:+-<>[]!";
        for(int i=0; i<=(*puntero_salida); i++){
            n = alfabeto[i];
        }
        caracter = n;

    } else{
        int otro = abs(*puntero_salida) % 72;
        char n;
        char alfabeto[73] = " abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.:+-<>[]!";
        for(int i=0; i<=otro; i++){
            n = alfabeto[i];
        }
        caracter = n;

    } 
    return caracter;
}

void Programa::ejecutar(){ 
    char* arr = setArr_op();
    for(int i = 0; i < largo_operaciones; i++){
        if(arr[i] != '!'){
            ejecutar_operador();
            ++puntero_operaciones;
        }                
    }
}

void Programa::terminar_programa(){
    delete[] operaciones;
    delete[] salida;
    puntero_operaciones = nullptr;
    puntero_salida = nullptr;
    inicio_salida = nullptr;
    fin_salida = nullptr;
}


/*
class Interprete 
RESUMEN: Se encarga de cargar, almacenar y ejecutar los programas que se le indiquen mediante el archivo y la clase Interprete
INPUT: ---
RETURNS: ---
*/

class Interprete {
    private:
        int cant_programas;     //Entero para guardar la cantidad de programas.
        int largo_salida;       //Entero para guardar el largo del arreglo de salida.
        int cargado;            //Entero para guardar el 
        Programa * programas;   //Puntero para inicializar el arreglo programas.
        int * salida;           //Puntero para inicializar el arreglo salida.
        bool ejecutando;        //Booleano para indicar que el programa cargado se está ejecutando.
        
    public:
        /*
        constructor Interprete
        RESUMEN: Se encarga de inicializar los parámetros iniciales en la clase Interprete
        INPUT: ---
        RETURNS: ---
        */
        Interprete (int cant_programas , int largo_salidas);
        
        /*
        destructor Interprete
        RESUMEN: Se encarga de reinicializar los parametros inciales en la clase Interprete
        INPUT: ---
        RETURNS: ---
        */
        ~Interprete();

        /*
        int setNum_programas
        RESUMEN: Se encarga de entregarle la cantidad de programas a la variable cant_programas
        INPUT: 
        -int n = Recibe un entero n que se obtiene a partir de guardar el valor de la segunda linea del archivo.
        RETURNS: 
        - int cant_programas = Retorna el nuevo valor de la cantidad de programas para que pueda ser utilizada en las demás funciones        
        */
        int setNum_programas(int n);

        /*
        int setLargo_salida
        RESUMEN: Se encarga de entregarle el largo máximo del arreglo salida a la variable largo_salida
        INPUT: 
        -int m = Recibe un entero m que se obtiene a partir de guardar el valor de la primera linea del archivo.
        RETURNS: 
        - int largo_salida = Retorna el nuevo valor del largo máximo del arreglo salida para que pueda ser utilizado en las demás funciones
        */
        int setLargo_salida(int m);

        /*
        Programa* arr_programas
        RESUMEN: Se encarga de llenar el arreglo programas declarado en el private
        INPUT: 
        -string* arr_programitas = Recibe un arreglo de string creado en el main a partir de la lectura y alamcenamiento de las linea correspondientes a los programas en el archivo
        RETURNS: 
        -Programa* programas = Retorna el arreglo programas ya rellenado
        */
        Programa* arr_programas(string* arr_programitas);        

        /*
        void cargar_programa
        RESUMEN: Se encarga de entregarle el indice del programa que se quiere cargar a la variable cargado
        INPUT: 
        - int n = Recibe un entero n que se obtiene por consola para indicar el programa que se quiere cargar
        RETURNS: ---
        */
        void cargar_programa (int n);

        /*
        void ejecutar_programa
        RESUMEN: Se encarga de ejecutar las instrucciones del programa cargado (accediento a la posicion "cargado" del arreglo de programas creado previamente) llamando a la funcion ejecutar de la clase programa
        INPUT: ---
        RETURNS: ---
        */
        void ejecutar_programa ();

        /*
        void mostrar_programa_cargado
        RESUMEN: Se encarga de "printear" o mostrar por pantalla el programa que se cargó
        INPUT: ---
        RETURNS: ---
        */
        void mostrar_programa_cargado ();
        
        /*
        bool esta_ejecutando
        RESUMEN: Se utiliza como indicador de que el programa continua en ejecución
        INPUT: ---
        RETURNS: 
        -bool ejecutando = Retorna la variable "ejecutando" con su valor inicial true para indicar que el programa está siendo ejecutado
        */
        bool esta_ejecutando ();

        /*
        void terminar ejecución
        RESUMEN: Se encarga de terminar la ejecución de la instrucciones cambiando el valor de la variable booleand ejecutando a false
        INPUT: ---
        RETURNS: ---
        */
        void terminar_ejecucion ();
        
};

Interprete::Interprete(int cant_programas , int largo_salidas) : cant_programas(0),largo_salida(0),cargado(-1),programas(nullptr),salida(nullptr),ejecutando(true){}

Interprete::~Interprete(){
    delete[] programas;
    delete[] salida;
}

int Interprete::setNum_programas(int n){
    cant_programas = n;
    return cant_programas;
}  

int Interprete::setLargo_salida(int m){
    largo_salida = m;
    return largo_salida;
}

Programa* Interprete::arr_programas(string* arr_programitas){
    programas = new Programa[cant_programas];
    for(int i = 0; i < cant_programas; i++){
        programas[i].setProgramita(arr_programitas[i]);
        programas[i].setLargo_op(arr_programitas[i]);
        programas[i].setArr_op();
        programas[i].p_op();
        programas[i].setLargo_sl(largo_salida);
        programas[i].setArr_salida();
        programas[i].p_sl();
    }
    return programas;
}

void Interprete::cargar_programa (int n){
    cargado = n;           
}

void Interprete::ejecutar_programa (){
    programas[cargado].ejecutar();
    cout<<'\n';
}

void Interprete::mostrar_programa_cargado (){    
    if (cargado == -1) {
        cout << "Sin instrucciones" << endl;
    } else {
        string a = programas[cargado].getProgramita();
        cout << a << endl;
    }
} 

bool Interprete::esta_ejecutando(){
    return ejecutando;
}

void Interprete::terminar_ejecucion (){
    ejecutando = false;
}



int main(){


    Programa programita(0); //Creamos una instancia programa para poder utilizar las funciones de esta clase
    Interprete inter(0,0); //Creamos una instancia interprete para poder utilizar las funciones de esta clase

    /*
    Abrimos el archivo y hacemos un condicional en caso de que el archivo no se abra correctamente
    */
    ifstream arch;
    arch.open("Programas.txt");
    if(!arch.is_open()){
        cout << "No se pudo abrir el archivo.";
        exit(1);
    }

    /*
    Almacenamos el largo de salida a partir de la primera linea del archivo
    */
    int largo_salida;
    arch >> largo_salida;
    programita.setLargo_sl(largo_salida);

    /*
    Almacenamos la cantidad de programas a partir de la segunda linea del archivo
    */
    int cant_prog;
    arch >> cant_prog;    

    /*
    Creamos el arreglo de strings guardando las lineas siguientes a los dos primeros enteros
    */
    
    string* arr_programitas = new string[cant_prog];

    for(int i = 0; i < cant_prog; i++){
        arch >> arr_programitas[i];
    }

    /*
    Creamos un arreglo de tipo Programa para almacenar todos los programas contenidos en el archivo
    */
    Programa* arr_prog = new Programa[cant_prog];

    for(int i = 0; i < cant_prog; i++){
        arr_prog[i].setProgramita(arr_programitas[i]);
        arr_prog[i].setLargo_op(arr_programitas[i]);
        arr_prog[i].setArr_op();
        arr_prog[i].p_op();
        arr_prog[i].setLargo_sl(largo_salida);
        arr_prog[i].setArr_salida();
        arr_prog[i].p_sl();
    }



    int cargado = -1; //Inicializamos una variable cargado en -1 para abordar los casos en los que no se cargue ningún programa
    char instruccion;  //Inicializamos la variable en la que iremos almacenando las instrucciones
    /*
    Hacemos un while que vaya iterando hasta que se entregue la instruccion 's' para terminar el programa
    */
    while (inter.esta_ejecutando()) {        
        cin >> instruccion;
        if (instruccion == 'c') {            
            cin >> cargado;
            inter.setNum_programas(cant_prog);
            inter.setLargo_salida(largo_salida);
            inter.arr_programas(arr_programitas);
            inter.cargar_programa(cargado);
        }      
        else if (instruccion == 'e') {
            if (cargado == -1) {} 
            else {
                inter.ejecutar_programa();
            }
        }        
        else if (instruccion == 'm') {
            inter.mostrar_programa_cargado();
        }         
        else if (instruccion == 's') {
            inter.terminar_ejecucion();
        }     
    }
    
    /*
    Liberamos la memoria de los arreglos creados en el main
    */
    delete[] arr_programitas;
    delete[] arr_prog;

    return 0;
}




