#ifndef GRAFO_H
#define GRAFO_H

#include <map>
#include <queue>
#include <vector>

struct Coord {
    long long x;
    long long y;
};

class Grafo {
private:
    std::map<int, int> idAIndice;
    std::vector<int> indiceAId;
    std::vector<std::vector<int>> adj;

    int obtenerOCrear(int id) {
        std::map<int, int>::iterator it = idAIndice.find(id);
        if (it != idAIndice.end()) {
            return it->second;
        }
        int nuevo = (int)indiceAId.size();
        idAIndice[id] = nuevo;
        indiceAId.push_back(id);
        adj.push_back(std::vector<int>());
        return nuevo;
    }

    void meterVecino(int u, int v) {
        for (size_t i = 0; i < adj[u].size(); i++) {
            if (adj[u][i] == v) return;
        }
        adj[u].push_back(v);
    }

public:
    void agregarArista(int idU, int idV) {
        int u = obtenerOCrear(idU);
        int v = obtenerOCrear(idV);
        meterVecino(u, v);
        meterVecino(v, u);
    }

    int numNodos() const {
        return (int)indiceAId.size();
    }

    int grado(int idx) const {
        return (int)adj[idx].size();
    }

    int getId(int idx) const {
        return indiceAId[idx];
    }

    int getIndice(int id) const {
        std::map<int, int>::const_iterator it = idAIndice.find(id);
        if (it == idAIndice.end()) return -1;
        return it->second;
    }

    std::vector<int> bfsDistancias(int origen) const {
        std::vector<int> dist(numNodos(), -1);
        std::queue<int> cola;

        dist[origen] = 0;
        cola.push(origen);

        while (!cola.empty()) {
            int u = cola.front();
            cola.pop();

            for (size_t i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i];
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    cola.push(v);
                }
            }
        }
        return dist;
    }
};

#endif
