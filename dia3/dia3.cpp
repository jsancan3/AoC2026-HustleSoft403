#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_set>

using namespace std;

struct Punt
{
    int f, c;

    bool operator==(const Punt& altre) const
    {
        return f == altre.f && c == altre.c;
    }
};

// Fem una clau unica juntant fila i columna per al unordered_set
struct HashPunt
{
    size_t operator()(const Punt& p) const
    {
        long long clau = ((long long)p.f << 32) ^ (unsigned int)p.c;
        return hash<long long>()(clau);
    }
};

long long part1(const vector<string>& mapa)
{
    int F = mapa.size();
    if (F == 0) return 0;

    unordered_set<Punt, HashPunt> arbres;
    vector<vector<int>> perFila(F);

    for (int f = 0; f < F; f++)
    {
        for (int c = 0; c < (int)mapa[f].size(); c++)
        {
            if (mapa[f][c] == '#')
            {
                arbres.insert({f, c});
                perFila[f].push_back(c);
            }
        }
    }

    long long res = 0;
    for (int f = 0; f < F; f++)
    {
        int k = perFila[f].size();
        for (int i = 0; i < k; i++)
        {
            for (int j = i + 1; j < k; j++)
            {
                int costat = perFila[f][j] - perFila[f][i];
                int fBaix = f + costat;
                if (fBaix >= F) break;

                if (arbres.count({fBaix, perFila[f][i]}) && arbres.count({fBaix, perFila[f][j]}))
                {
                    res++;
                }
            }
        }
    }
    return res;
}

// Per a la part 2 mirem tots els parells de # i calculem les altres dos cantonades girant 90 graus
long long part2(const vector<string>& mapa)
{
    int F = mapa.size();
    if (F == 0) return 0;

    unordered_set<Punt, HashPunt> arbres;
    vector<Punt> llista;

    for (int f = 0; f < F; f++)
    {
        for (int c = 0; c < (int)mapa[f].size(); c++)
        {
            if (mapa[f][c] == '#')
            {
                arbres.insert({f, c});
                llista.push_back({f, c});
            }
        }
    }

    long long costats = 0;
    int n = llista.size();

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            int df = llista[j].f - llista[i].f;
            int dc = llista[j].c - llista[i].c;

            // Costat cap a un sentit
            Punt p3 = {llista[i].f - dc, llista[i].c + df};
            Punt p4 = {llista[j].f - dc, llista[j].c + df};
            if (arbres.count(p3) && arbres.count(p4)) costats++;

            // Costat cap a l'altre sentit
            Punt q3 = {llista[i].f + dc, llista[i].c - df};
            Punt q4 = {llista[j].f + dc, llista[j].c - df};
            if (arbres.count(q3) && arbres.count(q4)) costats++;
        }
    }

    // Cada quadrat el comptem 4 vegades (una per costat)
    return costats / 4;
}

int main(int argc, char* argv[])
{
    string ruta = (argc > 1) ? argv[1] : "input.txt";
    ifstream f(ruta);
    if (!f.is_open())
    {
        cerr << "Error obrint " << ruta << "\n";
        return 1;
    }

    vector<string> mapa;
    string linia;
    while (getline(f, linia))
    {
        if (!linia.empty() && linia.back() == '\r') linia.pop_back();
        if (!linia.empty()) mapa.push_back(linia);
    }

    cout << "Parte 1: " << part1(mapa) << "\n";
    cout << "Parte 2: " << part2(mapa) << "\n";

    return 0;
}