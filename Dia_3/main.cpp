#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <unordered_set>

using namespace std;

int main() {
    vector<string> mapa;
    string fila;

    while (cin >> fila) {
        mapa.push_back(fila);
    }

    if (mapa.empty()) {
        cerr << "El mapa esta vacio." << endl;
        return 1;
    }

    int alto = mapa.size();
    int ancho = mapa[0].size();

    for (const string& linea : mapa) {
        if (static_cast<int>(linea.size()) != ancho) {
            cerr << "El mapa no es rectangular." << endl;
            return 1;
        }
    }

    vector<set<int>> arbolesPorFila(alto);
    vector<pair<int, int>> arboles;
    unordered_set<long long> posiciones;

    for (int y = 0; y < alto; y++) {
        for (int x = 0; x < ancho; x++) {
            if (mapa[y][x] == '#') {
                arbolesPorFila[y].insert(x);
                arboles.push_back({x, y});
                posiciones.insert(1LL * y * ancho + x);
            }
        }
    }

    // Parte 1: cuadrados alineados con la cuadricula.
    long long cuadradosAlineados = 0;

    for (int y = 0; y < alto; y++) {
        for (auto primero = arbolesPorFila[y].begin();
             primero != arbolesPorFila[y].end(); ++primero) {
            auto segundo = primero;
            ++segundo;

            for (; segundo != arbolesPorFila[y].end(); ++segundo) {
                int lado = *segundo - *primero;
                int filaInferior = y + lado;

                if (filaInferior < alto &&
                    arbolesPorFila[filaInferior].count(*primero) &&
                    arbolesPorFila[filaInferior].count(*segundo)) {
                    cuadradosAlineados++;
                }
            }
        }
    }

    // Parte 2: cuadrados con cualquier orientacion.
    long long cuadradosRepetidos = 0;

    for (int i = 0; i < static_cast<int>(arboles.size()); i++) {
        for (int j = i + 1; j < static_cast<int>(arboles.size()); j++) {
            int x1 = arboles[i].first;
            int y1 = arboles[i].second;
            int x2 = arboles[j].first;
            int y2 = arboles[j].second;

            int dx = x2 - x1;
            int dy = y2 - y1;

            // Giro de 90 grados en un sentido.
            int x3 = x1 - dy;
            int y3 = y1 + dx;
            int x4 = x2 - dy;
            int y4 = y2 + dx;

            if (x3 >= 0 && x3 < ancho && y3 >= 0 && y3 < alto &&
                x4 >= 0 && x4 < ancho && y4 >= 0 && y4 < alto &&
                posiciones.count(1LL * y3 * ancho + x3) &&
                posiciones.count(1LL * y4 * ancho + x4)) {
                cuadradosRepetidos++;
            }

            // Giro de 90 grados en el sentido contrario.
            x3 = x1 + dy;
            y3 = y1 - dx;
            x4 = x2 + dy;
            y4 = y2 - dx;

            if (x3 >= 0 && x3 < ancho && y3 >= 0 && y3 < alto &&
                x4 >= 0 && x4 < ancho && y4 >= 0 && y4 < alto &&
                posiciones.count(1LL * y3 * ancho + x3) &&
                posiciones.count(1LL * y4 * ancho + x4)) {
                cuadradosRepetidos++;
            }
        }
    }

    // Cada cuadrado se detecta una vez por cada uno de sus cuatro lados.
    long long cuadradosTotales = cuadradosRepetidos / 4;

    cout << "Parte 1: " << cuadradosAlineados << endl;
    cout << "Parte 2: " << cuadradosTotales << endl;

    return 0;
}
