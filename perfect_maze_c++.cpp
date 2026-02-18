#include <bits/stdc++.h>    //incluye casi todas las librerias standar de c++ de una vez. No es lo mas prolijo
using namespace std;    //Evita escribir std::cout, std::vector, deja usar las funciones, etc directamente

using coordenada = pair<int,int>;   //creamos un alias "coordenadas", pair<int,int> dos enteros:fila,columna
using grilla = vector<vector<char>>;    //alias "grilla" es una matriz dinamica de char(caracteres)

        //ENTRADA DE DATOS (VALIDACION)
static void pedir(int& filas, int& columnas){   //definir un metodo(static)//funcion estatica(static) pedir que no devuelve nada(void), 'int&' es significa referencia:lo que cambies adentro, cambia afuera(como devolver 2 valores)
  for(;;){  //bucle infinito(equivalente a while(true))
    cout<<"Ingrese filas (impar, minimo 11): "; if(!(cin>>filas)){cin.clear();cin.ignore(10000,'\n'); continue;} //pide un numero, lee el numero(cin>>filas), si fallo(!()), limpia error(cin.clear()), descarta basura(cin.ignore()), reinicia bucle(continue)
    cout<<"Ingrese columnas (impar, minimo 11): "; if(!(cin>>columnas)){cin.clear();cin.ignore(10000,'\n'); continue;}
    if(filas>=11 && columnas>=11 && (filas&1) && (columnas&1)) break;   //verifica si es impar(fila&1)(bitwise and con 1), si da 1(impar), si cumple todo sale del bucle(break)
    cout<<"Debe ser impar y >= 11.\n"; //si no cumple pide numero impar mayor o igual a 11 e impar
  }
}
        //GENERACION DEL LABERINTO
static grilla generar(int filas,int columnas){  //devuelve una grilla(matriz de caracteres(char))
  grilla laberinto(filas, vector<char>(columnas,'#'));  //crea una matriz filasXcolumnas llena de paredes(#)
  mt19937 generador((uint64_t)chrono::high_resolution_clock::now().time_since_epoch().count()); //mt(Mersenne Twister)generador de numeros aleatorios, aseguramos numero grande compatible con mt19937(uint64_t: conversion tipo(cast)), hora actual del sistema(chrono::high_...), tiempo transcurrido desde punto de referencia(.time_...), devolvemos tiempo como numero(.count()), OSEA generamos laberinto aleatorio con la hora actual para evitar que el laberinto se repita

  int f=1,c=1; laberinto[f][c]=' '; //empieza en (1,1) y lo vuelve pasillo(' ')
  while(f!=filas-2 || c!=columnas-2){ //mientras no llegue a la meta interior fila-2, columna-2
    vector<coordenada> opciones; //lista de movimientos posibles
    if(f+1<=filas-2) opciones.push_back({f+1,c});   //si bajo una fila(f+1), sin salirmo del laberinto(fila-2), agrego esa posicion a la lista de opciones(opciones.push_back(f+1,c))
    if(c+1<=columnas-2) opciones.push_back({f,c+1});    //si avanzo una columna(c+1), sin salirmo del laberinto(columna-2), agrego esa posicion a la lista de opciones(opciones.push_back(f,c+1))
    auto elegido = opciones[uniform_int_distribution<int>(0,(int)opciones.size()-1)(generador)];  //elige una coordenada al azar de la lista 'opciones', crea un generador de números enteros aleatorios(uniform_..)
    f=elegido.first; c=elegido.second; laberinto[f][c]=' '; //acceso a la fila/columna del 'pair'
  }

  uniform_int_distribution<int> F(1,filas-2), C(1,columnas-2);  //dsitribucion para sacar filas/columnas aleatorios dentro del interior
  for(int i=0, extra=(filas*columnas)/4; i<extra; i++){ 
    int ff=F(generador), cc=C(generador);   //repite extra veces: abre huecos extra(25% del total)
    if(laberinto[ff][cc]=='#') laberinto[ff][cc]=' ';   //si habia pared, la convierte en pasillo
  }

  laberinto[1][1] = ' ';
  laberinto[filas-2][columnas-2] = ' ';
  laberinto[1][0] = 'E';
  laberinto[filas-2][columnas-1] = 'S';
  return laberinto;
}

        //BFS (RESOLVER EL LABERINTO)
static bool bfs(const grilla& laberinto, vector<vector<coordenada>>& padre){    //si encontro camino devuelve true/false, no copia ni modifica el laberinto(const grilla&), 'padre' se llena con el 'de donde vine' para reconstruir el camino
  int filas=laberinto.size(), columnas=laberinto[0].size(); //obtiene dimensiones
  vector<vector<char>> visitado(filas, vector<char>(columnas,0));   //matriz 0/1: 0 no visitado, 1 visitado, 'char' para optimizacion de memoria
  queue<coordenada> cola;   //cola FIFO para BFS
  coordenada inicio = {1,0};    
  coordenada salida = {filas-2,columnas-1};
  cola.push(inicio); visitado[inicio.first][inicio.second]=1; padre[inicio.first][inicio.second]={-1,-1};   //mete el inicio(cola.push(inicio)), marca visitado(visitado[]), y marca que el inicio no tiene padre(padre[][])

  int df[4]={-1,1,0,0}, dc[4]={0,0,-1,1};   //cambios de fila/columna para 4 direcciones
  while(!cola.empty()){     //mientras haya posiciones pendientes
    coordenada actual = cola.front(); cola.pop();   //toma el primero y lo saca de la cola
    int f = actual.first, c = actual.second;    

    if(coordenada{f,c}==salida) return true;    //si llegaste a la salida, terminas
    for(int k=0;k<4;k++){   //prueba las 4 direcciones
      int nf=f+df[k], nc=c+dc[k];   
      if(nf<0||nf>=filas||nc<0||nc>=columnas||visitado[nf][nc]||laberinto[nf][nc]=='#') continue;   //si esta fuera, ya visitado o es pared, se salta
      visitado[nf][nc]=1; padre[nf][nc]={f,c}; cola.push({nf,nc});  //marca, guarda padre, y mete el vecino en cola
    }
  }
  return false; //si termina el while sin salida devuelve false
}

        //MARCAR EL CAMINO ENCONTRADO
static int marcar(grilla& laberinto, const vector<vector<coordenada>>& padre){  //modifica el laberinto(por referencia) y devuelve cantidad de pasos
  int filas=laberinto.size(), columnas=laberinto[0].size(), pasos=0;
  for(int f=filas-2, c=columnas-1; !(f==1 && c==0); ){  //al encontrar la salida marca empezando desde la salida y retrocede hasta la entrada
      auto anterior=padre[f][c]; if(anterior.first==-1) break;  //toma el padre, si no existe, corta
      if(laberinto[f][c]!='S') laberinto[f][c]='+', pasos++;    //marca +   
      f=anterior.first; c=anterior.second;  //retrocede al padre
  }
  laberinto[1][0]='E'; laberinto[filas-2][columnas-1]='S';  //marca la entrada y la salida
  return pasos;     //devuelve los pasos
}

        //IMPRESION DEL LABERINTO
static void imprimir(const grilla& laberinto){      //imprime la grilla
  for(auto& fila: laberinto){   //recorre filas(for-each), evita copiar(auto&)
    for(char celda: fila) cout<<celda<<' '; cout<<'\n'; }     //recorre cada celda, imprime celda y un espacio
  cout<<'\n';   //\n salto de linea
}

     //INICIAR PROGRAMA
int main(){
  int filas = 11, columnas = 11; //definimos tamanho de laberinto por defecto 11x11
  auto laberinto = generar(filas, columnas); //genera el laberinto con esas dimensiones y lo guarda en 'laberinto', 'auto' deduce que es una grilla
  //crea la matriz padre(matriz de coordenadas) del mismo tamanho para guardar el origen de cada celda durante el BFS                             
  vector<vector<coordenada>> padre(filas, vector<coordenada>(columnas, {-1,-1})); //cada celda guarda una coordana inicializada en (-1, -1); cada fila es un vector de columnas coordenadas; -1,-1 significa sin 'padre' aun no se llego a esa celda 

  if(bfs(laberinto, padre)){    //si encuentra camino ejecuta el BFS
    int pasos = marcar(laberinto, padre);   //marca el camino con '+' y cuenta pasos
    cout << "Laberinto por defecto resuelto (11x11)\nPasos: " << pasos << "\n"; //avisa que resolvio el laberinto y en cuantos pasos
  } 

  imprimir(laberinto);  //muestra laberinto en consola

  //Preguntar si el usuario quiere cambiar dimensiones o seguir
  char opcion;  //declara una variable para guardar la respuesta del usuario (s/n)
  cout << "Desea ingresar otras dimensiones? (s/n): ";  //pregunta y muestra opciones
  cin >> opcion;    //lee la respuesta del usuario

  if(opcion=='s' || opcion=='S'){   //si el usuario dijo "si" lo toma aunque sea minuscula o mayuscula
    pedir(filas, columnas);     //llama funcion pedir y pide nuevas dimensiones al usuario(valida impar y minimo)
    laberinto = generar(filas, columnas);   //genera un laberinto nuevo con el tamanho elegido

    // IMPORTANTE: rehacer padre con el nuevo tamaño
    padre.assign(filas, vector<coordenada>(columnas, {-1,-1}));

    if(bfs(laberinto, padre)){
      int pasos = marcar(laberinto, padre);     //marca el camino del BFS en el laberinto y guarda cuántos pasos tiene
      cout << "Nuevo laberinto resuelto (BFS)\nPasos del camino: " << pasos << "\n";    //avisa que resolvio y en cuantos pasos
    } 

    imprimir(laberinto);    //muestra laberinto en consola
  } else {  //
    cout << "Quedamos con el laberinto ya resuelto mostrado.\n";    //avisa que el usuario eligio quedarse con el laberinto por defecto
  }
}