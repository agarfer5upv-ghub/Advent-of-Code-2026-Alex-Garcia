#include <iostream>
#include <sstream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <string>
#include <cstdlib>

using namespace std;

vector<int> bfs(int inicio, const vector<vector<int>>& grafo) {
    vector<int> distancias(grafo.size(), -1);
    queue<int> pendientes;
    distancias[inicio] = 0;
    pendientes.push(inicio);

    while (!pendientes.empty()) {
        int actual = pendientes.front();
        pendientes.pop();
        for (int vecino : grafo[actual]) {
            if (distancias[vecino] == -1) {
                distancias[vecino] = distancias[actual] + 1;
                pendientes.push(vecino);
            }
        }
    }
    return distancias;
}

int main() {
    unordered_map<int, int> indice;
    vector<int> identificadores;
    vector<pair<int, int>> conexiones;
    string linea;

    while (getline(cin, linea)) {
        if (linea.empty()) continue;
        size_t guion = linea.find('-');
        if (guion == string::npos) {
            cerr << "Formato de entrada incorrecto." << endl;
            return 1;
        }
        int origen = stoi(linea.substr(0, guion));
        if (!indice.count(origen)) {
            indice[origen] = identificadores.size();
            identificadores.push_back(origen);
        }
        stringstream elementos(linea.substr(guion + 1));
        string valor;
        while (getline(elementos, valor, ',')) {
            if (valor.empty()) continue;
            int destino = stoi(valor);
            if (!indice.count(destino)) {
                indice[destino] = identificadores.size();
                identificadores.push_back(destino);
            }
            conexiones.push_back({origen, destino});
        }
    }

    int cantidad = identificadores.size();
    int lado = 1;
    while (lado * lado < cantidad) lado++;
    if (lado * lado != cantidad || lado % 2 == 0) {
        cerr << "La cuadrícula debe ser cuadrada y tener lado impar." << endl;
        return 1;
    }

    vector<vector<int>> grafo(cantidad);
    for (const auto& conexion : conexiones) {
        int a = indice[conexion.first], b = indice[conexion.second];
        grafo[a].push_back(b);
        grafo[b].push_back(a);
    }
    for (auto& vecinos : grafo) {
        sort(vecinos.begin(), vecinos.end());
        vecinos.erase(unique(vecinos.begin(), vecinos.end()), vecinos.end());
    }

    vector<int> esquinas;
    for (int i = 0; i < cantidad; i++) {
        if (grafo[i].size() == 2) esquinas.push_back(i);
    }
    if (esquinas.size() != 4) {
        cerr << "No se han podido identificar las cuatro esquinas." << endl;
        return 1;
    }

    int esquinaA = -1, esquinaB = -1, distanciaMinima = cantidad;
    vector<vector<int>> distanciasEsquinas;
    for (int esquina : esquinas) distanciasEsquinas.push_back(bfs(esquina, grafo));
    for (int i = 0; i < 4; i++) {
        for (int j = i + 1; j < 4; j++) {
            int distancia = distanciasEsquinas[i][esquinas[j]];
            if (distancia > 0 && distancia < distanciaMinima) {
                distanciaMinima = distancia;
                esquinaA = esquinas[i];
                esquinaB = esquinas[j];
            }
        }
    }
    if (esquinaA == -1) {
        cerr << "No se han encontrado esquinas adyacentes." << endl;
        return 1;
    }

    vector<int> da = bfs(esquinaA, grafo);
    vector<int> db = bfs(esquinaB, grafo);
    vector<pair<int, int>> posicion(cantidad);
    for (int i = 0; i < cantidad; i++) {
        int x = (da[i] - db[i] + lado - 1) / 2;
        int y = (da[i] + db[i] - (lado - 1)) / 2;
        posicion[i] = {x, y};
    }

    int centro = -1;
    for (int i = 0; i < cantidad; i++) {
        if (da[i] == lado - 1 && db[i] == lado - 1) {
            centro = i;
            break;
        }
    }
    if (centro == -1) {
        cerr << "No se ha encontrado el nodo central." << endl;
        return 1;
    }
    cout << "Parte 1: " << identificadores[centro] << endl;

    if (!indice.count(1) || !indice.count(2) || !indice.count(3) || !indice.count(2026)) {
        cerr << "Faltan identificadores necesarios para la segunda parte." << endl;
        return 1;
    }
    int uno = indice[1], dos = indice[2], tres = indice[3], objetivo = indice[2026];
    const int wx[3] = {47, 29, 56};
    const int wy[3] = {30, 59, 35};
    bool encontrado = false;

    for (int intercambio = 0; intercambio < 2; intercambio++) {
        for (int sx = -1; sx <= 1; sx += 2) {
            for (int sy = -1; sy <= 1; sy += 2) {
                auto transformar = [&](pair<int, int> p) {
                    if (intercambio == 0) return pair<int, int>(sx * p.first, sy * p.second);
                    return pair<int, int>(sx * p.second, sy * p.first);
                };
                pair<int, int> p1 = transformar(posicion[uno]);
                pair<int, int> p2 = transformar(posicion[dos]);
                pair<int, int> p3 = transformar(posicion[tres]);
                int ox = wx[0] - p1.first;
                int oy = wy[0] - p1.second;
                if (ox + p2.first == wx[1] && oy + p2.second == wy[1] &&
                    ox + p3.first == wx[2] && oy + p3.second == wy[2]) {
                    pair<int, int> resultado = transformar(posicion[objetivo]);
                    cout << "Parte 2: " << ox + resultado.first << "," << oy + resultado.second << endl;
                    encontrado = true;
                }
            }
        }
    }
    if (!encontrado) {
        cerr << "No se ha podido determinar la orientación de la cuadrícula." << endl;
        return 1;
    }
    return 0;
}
