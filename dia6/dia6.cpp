#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <cmath>

using namespace std;

struct Punt2D {
    long long x, y;
};

class GrafLlums {
private:
    unordered_map<int, unordered_set<int>> adj;

    // BFS estandard per a traure la distancia minima des d'un node
    unordered_map<int, int> bfsDistancies(int origen) const {
        unordered_map<int, int> dist;
        queue<int> cua;

        dist[origen] = 0;
        cua.push(origen);

        while (!cua.empty()) {
            int u = cua.front();
            cua.pop();

            auto it = adj.find(u);
            if (it == adj.end()) continue;

            for (int v : it->second) {
                if (!dist.count(v)) {
                    dist[v] = dist[u] + 1;
                    cua.push(v);
                }
            }
        }
        return dist;
    }

    // Reconstruim (fila, col) amb la distancia BFS a dos cantonades adjacents
    unordered_map<int, Punt2D> posicionsGrid() const {
        int n = adj.size();
        int costat = (int)llround(sqrt(n));

        vector<int> cantonades;
        for (const auto& par : adj) {
            if (par.second.size() == 2) {
                cantonades.push_back(par.first);
            }
        }

        int c0 = cantonades[0];
        auto d0 = bfsDistancies(c0);

        int c1 = -1;
        for (int c : cantonades) {
            if (c != c0 && d0[c] == costat - 1) {
                c1 = c;
                break;
            }
        }
        auto d1 = bfsDistancies(c1);

        unordered_map<int, Punt2D> pos;
        for (const auto& par : adj) {
            int id = par.first;
            int r = (d0[id] + d1[id] - (costat - 1)) / 2;
            int c = (d0[id] - d1[id] + (costat - 1)) / 2;
            pos[id] = {r, c};
        }
        return pos;
    }

public:
    void afegirAresta(int u, int v) {
        adj[u].insert(v);
        adj[v].insert(u);
    }

    // Part 1: node que esta a la mateixa distancia de les 4 cantonades
    int llumCentral() const {
        int n = adj.size();
        int costat = (int)llround(sqrt(n));
        int radi = costat - 1;

        vector<unordered_map<int, int>> distCantonades;
        for (const auto& par : adj) {
            if (par.second.size() == 2) {
                distCantonades.push_back(bfsDistancies(par.first));
            }
        }

        for (const auto& par : adj) {
            int id = par.first;
            bool esCentre = true;
            for (int k = 0; k < (int)distCantonades.size(); k++) {
                if (distCantonades[k][id] != radi) {
                    esCentre = false;
                    break;
                }
            }
            if (esCentre) return id;
        }
        return -1;
    }

    // Part 2: transformacio lineal a partir de les 3 llums de referencia (1, 2 i 3)
    Punt2D coordenadaFinal(int objectiu, Punt2D ref1, Punt2D ref2, Punt2D ref3) const {
        auto pos = posicionsGrid();

        Punt2D p1 = pos[1], p2 = pos[2], p3 = pos[3], pObj = pos[objectiu];

        long long dr1 = p1.x - p3.x, dc1 = p1.y - p3.y;
        long long dr2 = p2.x - p3.x, dc2 = p2.y - p3.y;
        long long det = dr1 * dc2 - dr2 * dc1;

        long long dX1 = ref1.x - ref3.x, dX2 = ref2.x - ref3.x;
        long long a = (dX1 * dc2 - dX2 * dc1) / det;
        long long b = (dr1 * dX2 - dr2 * dX1) / det;

        long long dY1 = ref1.y - ref3.y, dY2 = ref2.y - ref3.y;
        long long d = (dY1 * dc2 - dY2 * dc1) / det;
        long long e = (dr1 * dY2 - dr2 * dY1) / det;

        long long xFinal = ref3.x + a * (pObj.x - p3.x) + b * (pObj.y - p3.y);
        long long yFinal = ref3.y + d * (pObj.x - p3.x) + e * (pObj.y - p3.y);

        return {xFinal, yFinal};
    }
};

int main(int argc, char* argv[]) {
    string ruta = (argc > 1) ? argv[1] : "input.txt";
    ifstream in(ruta);
    if (!in.is_open()) {
        cerr << "No s'ha pogut obrir " << ruta << "\n";
        return 1;
    }

    GrafLlums graf;
    string linia;
    while (getline(in, linia)) {
        if (!linia.empty() && linia.back() == '\r') linia.pop_back();
        if (linia.empty()) continue;

        size_t guio = linia.find('-');
        if (guio == string::npos) continue;

        int u = stoi(linia.substr(0, guio));
        stringstream ss(linia.substr(guio + 1));
        string item;
        while (getline(ss, item, ',')) {
            if (!item.empty()) {
                graf.afegirAresta(u, stoi(item));
            }
        }
    }

    Punt2D res2 = graf.coordenadaFinal(2026, {47, 30}, {29, 59}, {56, 35});

    cout << "Part 1: " << graf.llumCentral() << "\n";
    cout << "Part 2: " << res2.x << "," << res2.y << "\n";

    return 0;
}