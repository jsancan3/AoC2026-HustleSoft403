#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Grafo.h"

using namespace std;

Coord sacarPosGrid(int idx, const vector<int>& d0, const vector<int>& d1, int lado) {
    Coord p;
    p.x = (d0[idx] + d1[idx] - (lado - 1)) / 2;
    p.y = (d0[idx] - d1[idx] + (lado - 1)) / 2;
    return p;
}

bool cargarGrafo(const string& ruta, Grafo& grafo) {
    ifstream fich(ruta);
    if (!fich.is_open()) {
        return false;
    }

    string linea;
    while (getline(fich, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (linea.empty()) continue;

        size_t posGuion = linea.find('-');
        if (posGuion == string::npos) continue;

        int u = stoi(linea.substr(0, posGuion));
        stringstream ss(linea.substr(posGuion + 1));
        string trozo;
        while (getline(ss, trozo, ',')) {
            if (!trozo.empty()) {
                grafo.agregarArista(u, stoi(trozo));
            }
        }
    }
    fich.close();
    return true;
}

int main(int argc, char* argv[]) {
    string ruta = (argc > 1) ? argv[1] : "input.txt";
    Grafo grafo;
    if (!cargarGrafo(ruta, grafo)) {
        cerr << "Error abriendo " << ruta << endl;
        return 1;
    }

    int n = grafo.numNodos();
    int lado = (int)llround(sqrt((double)n));

    // Las 4 esquinas son los unicos nodos con grado 2
    vector<int> esquinas;
    for (int i = 0; i < n; i++) {
        if (grafo.grado(i) == 2) {
            esquinas.push_back(i);
        }
    }
    if (esquinas.size() < 4) {
        cerr << "No se encontraron las 4 esquinas del tablero" << endl;
        return 1;
    }

    vector<vector<int>> distEsquinas;
    for (size_t i = 0; i < esquinas.size(); i++) {
        distEsquinas.push_back(grafo.bfsDistancias(esquinas[i]));
    }

    // Parte 1: la luz central esta a distancia (lado - 1) de las 4 esquinas
    int centro = -1;
    for (int i = 0; i < n; i++) {
        bool vale = true;
        for (size_t k = 0; k < distEsquinas.size(); k++) {
            if (distEsquinas[k][i] != lado - 1) {
                vale = false;
                break;
            }
        }
        if (vale) {
            centro = grafo.getId(i);
            break;
        }
    }
    cout << "Parte 1: " << centro << endl;

    // Parte 2: usamos dos esquinas del mismo borde para obtener (fila, col)
    int idxAdyacente = -1;
    for (size_t i = 1; i < esquinas.size(); i++) {
        if (distEsquinas[0][esquinas[i]] == lado - 1) {
            idxAdyacente = (int)i;
            break;
        }
    }

    int id1 = grafo.getIndice(1);
    int id2 = grafo.getIndice(2);
    int id3 = grafo.getIndice(3);
    int idObj = grafo.getIndice(2026);
    if (idxAdyacente == -1 || id1 == -1 || id2 == -1 || id3 == -1 || idObj == -1) {
        cerr << "Faltan luces de referencia (1, 2, 3 o 2026) para la Parte 2" << endl;
        return 1;
    }

    Coord p1 = sacarPosGrid(id1, distEsquinas[0], distEsquinas[idxAdyacente], lado);
    Coord p2 = sacarPosGrid(id2, distEsquinas[0], distEsquinas[idxAdyacente], lado);
    Coord p3 = sacarPosGrid(id3, distEsquinas[0], distEsquinas[idxAdyacente], lado);
    Coord pObj = sacarPosGrid(idObj, distEsquinas[0], distEsquinas[idxAdyacente], lado);

    // Coordenadas objetivo del enunciado: 1->(47,30), 2->(29,59), 3->(56,35)
    long long dr1 = p1.x - p3.x;
    long long dc1 = p1.y - p3.y;
    long long dr2 = p2.x - p3.x;
    long long dc2 = p2.y - p3.y;
    long long det = dr1 * dc2 - dr2 * dc1;
    if (det == 0) {
        cerr << "Las luces de referencia son colineales" << endl;
        return 1;
    }

    long long dx1 = 47 - 56;
    long long dx2 = 29 - 56;
    long long a = (dx1 * dc2 - dx2 * dc1) / det;
    long long b = (dr1 * dx2 - dr2 * dx1) / det;

    long long dy1 = 30 - 35;
    long long dy2 = 59 - 35;
    long long d = (dy1 * dc2 - dy2 * dc1) / det;
    long long e = (dr1 * dy2 - dr2 * dy1) / det;

    long long xFinal = 56 + a * (pObj.x - p3.x) + b * (pObj.y - p3.y);
    long long yFinal = 35 + d * (pObj.x - p3.x) + e * (pObj.y - p3.y);

    cout << "Parte 2: " << xFinal << "," << yFinal << endl;

    return 0;
}
