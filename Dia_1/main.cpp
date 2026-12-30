#include <iostream>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    unordered_map<long long, int> frecuencias;
    long long id;

    while (cin >> id) {
        frecuencias[id]++;
    }

    vector<pair<long long, int>> ids;
    for (const auto& elemento : frecuencias) {
        ids.push_back(elemento);
    }

    if (ids.size() < 3) {
        cerr << "La entrada debe contener al menos tres identificadores distintos." << endl;
        return 1;
    }

    sort(ids.begin(), ids.end(), [](const pair<long long, int>& a, const pair<long long, int>& b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });

    long long mas_frecuentes = ids[0].first * ids[1].first * ids[2].first;

    sort(ids.begin(), ids.end(), [](const pair<long long, int>& a, const pair<long long, int>& b) {
        if (a.second != b.second) {
            return a.second < b.second;
        }
        return a.first < b.first;
    });

    long long menos_frecuentes = ids[0].first * ids[1].first * ids[2].first;

    cout << "Parte 1: " << mas_frecuentes << endl;
    cout << "Parte 2: " << menos_frecuentes << endl;

    return 0;
}
