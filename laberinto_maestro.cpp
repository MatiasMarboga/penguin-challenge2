#include <iostream>
#include <random>
#include <algorithm>
#include <vector>
#include <queue>
#include <utility>
#include <chrono>


using namespace std;


//1. leer_tamanho(tamanho configurable)
    //obtenemos filas y columnas desde parametros externos(por usuario en consola), si no hay parametro usa 10x10
    //"permitimos cambiar tamanho sin tocar codigo fuente"
    //“Comencé con un tamaño fijo para validar generación y resolución antes de generalizar"
void leer_tamanho(int argc, char* argv[], int& filas, int& columnas){
    if (argc >= 3){
        filas = stoi(argv[1]);
        columnas = stoi(argv[2]);
    } else {
        filas = 11;
        columnas = 11;
    }

    if (filas < 5) filas = 5;
    if (columnas < 5) columnas = 5;
}

void pedir_dimensiones(int& filas, int& columnas) {
    while (true) {
        cout << "Ingrese filas (impar, minimo 11): ";
        cin >> filas;
        cout << "Ingrese columnas (impar, minimo 11): ";
        cin >> columnas;

        if (!cin) {                 // si el usuario escribió letras, etc.
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Entrada invalida. Intente de nuevo.\n";
            continue;
        }

        if (filas < 11 || columnas < 11) {
            cout << "Minimo permitido: 11x11.\n";
            continue;
        }

        if (filas % 2 == 0 || columnas % 2 == 0) {
            cout << "Debe ser impar (ej: 11, 13, 15...).\n";
            continue;
        }

        break;
    }
}


//2. generar_laberinto(siempre resoluble)
    //creamos un laberinto aleatorio garantizando camino entre entrada y salida; generar un perfect maze con DFS "carvando" caminos
    //"no genero al azar y luego reintento; lo construyo resoluble desde el inicio"

vector<vector<char>> generar_laberinto(int filas, int columnas) {
    vector<vector<char>> laberinto(filas, vector<char>(columnas, '#'));

    // RNG
    mt19937 gen((unsigned)chrono::high_resolution_clock::now().time_since_epoch().count());

    // 1) Carvar un camino garantizado dentro del tablero (evitando el borde)
    int r = 1, c = 1;
    if (filas < 3 || columnas < 3) {  // seguridad mínima
        laberinto[0][0] = 'E';
        laberinto[filas - 1][columnas - 1] = 'S';
        return laberinto;
    }

    laberinto[r][c] = ' ';

    while (r != filas - 2 || c != columnas - 2) {
        vector<pair<int,int>> opciones;

        // Solo mover dentro del "interior" (1 .. filas-2 / 1 .. cols-2)
        if (r + 1 <= filas - 2) opciones.push_back({r + 1, c});
        if (c + 1 <= columnas - 2) opciones.push_back({r, c + 1});

        // Elegimos al azar entre opciones (siempre avanza hacia la salida interior)
        uniform_int_distribution<int> dist(0, (int)opciones.size() - 1);
        auto elegido = opciones[dist(gen)];

        r = elegido.first;
        c = elegido.second;
        laberinto[r][c] = ' ';
    }

    // 2) Abrir caminos extra aleatorios SOLO en el interior (no tocar bordes)
    uniform_int_distribution<int> distFila(1, filas - 2);
    uniform_int_distribution<int> distCol(1, columnas - 2);

    int extra = (filas * columnas) / 4;
    for (int i = 0; i < extra; i++) {
        int rr = distFila(gen);
        int cc = distCol(gen);
        if (laberinto[rr][cc] == '#') laberinto[rr][cc] = ' ';
    }

    // 3) Bordes cerrados (ya lo están) y marcar E/S dentro del laberinto
    laberinto[1][1] = 'E';
    laberinto[filas - 2][columnas - 2] = 'S';

    return laberinto;
}

//3. imprimir_laberinto(visualizacion clara)
    //imprimimos la matriz
    //muros #, caminos ., entrada E, salida S, camino resuelto +
    //"salida legible y verificable"
void imprimir_laberinto(const vector<vector<char>>& laberinto) {
    for (const auto& filas : laberinto){
        for (char celda: filas){
            cout << celda << ' ';
        }
        cout << '\n';
    }
    cout << '\n';
}

bool resolver_bfs(const vector<vector<char>>& lab, vector<vector<pair<int,int>>>& padre) {
    int filas = (int)lab.size();
    int columnas = (int)lab[0].size();

    vector<vector<bool>> visitado(filas, vector<bool>(columnas, false));
    queue<pair<int,int>> q;

    pair<int,int> inicio = {1, 1};
    pair<int,int> fin    = {filas - 2, columnas - 2};


    q.push(inicio);
    visitado[inicio.first][inicio.second] = true;
    padre[inicio.first][inicio.second] = {-1, -1};


    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    while (!q.empty()) {
        auto actual = q.front(); q.pop();
        int r = actual.first, c = actual.second;

        if (r == fin.first && c == fin.second) return true;

        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];

            if (nr < 0 || nr >= filas || nc < 0 || nc >= columnas) continue;
            if (visitado[nr][nc]) continue;
            if (lab[nr][nc] == '#') continue; // pared

            visitado[nr][nc] = true;
            padre[nr][nc] = {r, c};
            q.push({nr, nc});
        }
    }

    return false;
}

int marcar_camino(vector<vector<char>>& laberinto,
                  const vector<vector<pair<int,int>>>& padre) {
    int filas = (int)laberinto.size();
    int columnas = (int)laberinto[0].size();

    int pasos = 0;
    int r = filas - 2, c = columnas - 2;
    
    while (!(r == 1 && c == 1)) {
        auto p = padre[r][c];
        if (p.first == -1 && p.second == -1) break;

        if (laberinto[r][c] != 'S') {
            laberinto[r][c] = '+';
            pasos++;
        }

        r = p.first;
        c = p.second;
    }
    laberinto[1][1] = 'E';
    laberinto[filas - 2][columnas - 2] = 'S';

    return pasos;
}



//5. marcar_camino(mostrar recorrido resuelto)
    //desde S, va siguiendo 'padre' hacia E y marca + en el laberinto (sin pisar E y S)
    //"separe busqueda de reconstruccion para claridad"

int main() {
    int filas, columnas;
    pedir_dimensiones(filas, columnas);

    auto laberinto = generar_laberinto(filas, columnas);

    vector<vector<pair<int,int>>> padre(filas, vector<pair<int,int>>(columnas, {-1,-1}));

    bool ok = resolver_bfs(laberinto, padre);


    int pasos = 0;
    if (ok) {
        pasos = marcar_camino(laberinto, padre);
        cout << "Laberinto resuelto (BFS)\n";
    } else {
        cout << "No se encontro camino.\n";
    }

    cout << "Pasos del camino: " << pasos << "\n";
    imprimir_laberinto(laberinto);

    return 0;
}


//1. Generarlaberinto:
//generacion aleatoria
    //Generamos el laberinto de manera aleatoria

//contar con entrada(esquina superior izquierda) y salida(esquina inferior derecha), siempre conectados 
    //definimos la entrada y salida dentro del tablero
        //la entrada debe estar en la esquina superior izquierda
        //la salida debe estar en la esquina inferior derecha
            //ambos deben estar conectados siempre

//almenos un camino valido entre ambos extremos
    //debe existir almenos un camino valido entre ambos extremos
        //si es posible de equivocacion de camino que lo marque como "ya pase por aca" de alguna manera y vuelva a pasar por el mismo lugar, como si fuera que marco la casilla

//2. Resolucion automatica:
//implementar un algoritmo que resuelva automaticamente el laberinto
    //el laberinto se debe resolver automaticamente
//Backtracking, BFS o cualquier enfoque logico que te lleve al exito
    //escoger un efoque logico para la resolucion del laberinto y el porque de la eleccion, Backtracking, BFS, o DFS, y saber la diferencias entre si

//3. Tamanho configurable:
//el laberinto debe comenzar con un tamanho fijo(ej: 10x10)
    //debe haber un tamanho fijo del tablero de 10x10 
//hacer que su tamanho se pueda definir con parametros externos, sin tocar codigo fuente
    //tambien debe haber la posibilidad de definir el tamanho del tablero por consola mediante un input o similar, sin tocar codigo fuente, como base tablero de 10x10 como minimo

//4. Visualizacion clara:
//representar el laberinto en consola usando caracteres ASCII o emojis; -Muros: #, -Caminos: *, -Entrada y salida marcadas claramente
    //el laberinto debe estar construido y visualizado en consola mediante caracteres ASCII: # Muros, . Camino libre, E entrada, S salida
//la visualizacion debe permitir ver el recorrido resuelto
    //al final se debe mostrar el recorrido resuelto, supongo que el camino correcto marcado con algo como "+"
    
//5. Organizacion & Optimizacion
//Separa el programa en partes claras: -Generacion de laberinto, -Visualizacion, -Resolucion
    //separa en funciones claras de: Generacion del laberinto aleatoriamente, Mostrar el tablero que seria el laberinto que se genero aleatoriamente, Metodo de resolucion del laberinto
//Toma de mediciones de tiempo de ejecucion para laberintos de distintos tamanhos
    //al final mostrar cuanto demoro en resolverse el laberinto, puede ser tiempo de resolucion, longitug/turnos/cantidad de pasos
//Usa estructuras de datos eficiente para velocidad y legibilidad
    //administracion de los datos de manera eficiente, optimizacion




    //1. leer_tamanho(tamanho configurable)
        //obtenemos filas y columnas desde parametros externos(por usuario en consola), si no hay parametro usa 10x10
        //"permitimos cambiar tamanho sin tocar codigo fuente"


    //2. generar_laberinto(siempre resoluble)
        //creamos un laberinto aleatorio garantizando camino entre entrada y salida; generar un perfect maze con DFS "carvando" caminos
        //"no genero al azar y luego reintento; lo construyo resoluble desde el inicio"

    //3. imprimir_laberinto(visualizacion clara)
        //imprimimos la matriz
        //muros #, caminos ., entrada E, salida S, camino resuelto +
        //"salida legible y verificable"

    //4. resolver_bfs(resolucion automatica)
        //encontramos camino desde E a S con BFS
        //usa 'queue'
        //usa 'visitado'
        //guarda 'padre' para recontruir ruta

    //5. marcar_camino(mostrar recorrido resuelto)
        //desde S, va siguiendo 'padre' hacia E y marca + en el laberinto (sin pisar E y S)
        //"separe busqueda de reconstruccion para claridad"

