#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

const int NCOL = 6;

int aIndex(char c)
{
    if (c == 'r') return 0;
    if (c == 'o') return 1;
    if (c == 'y') return 2;
    if (c == 'g') return 3;
    if (c == 'b') return 4;
    if (c == 'v') return 5;
    return -1;
}

// BFS en el graf ciclic r->o->y->g->b->v->r
// ull: si origen == desti ha de fer la volta sencera (distancia 6)
int distBFS(const vector<vector<int>>& adj, int origen, int desti)
{
    vector<int> d(NCOL, -1);
    queue<int> q;

    for (int vei : adj[origen])
    {
        d[vei] = 1;
        q.push(vei);
    }

    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        if (u == desti) return d[u];

        for (int v : adj[u])
        {
            if (d[v] == -1)
            {
                d[v] = d[u] + 1;
                q.push(v);
            }
        }
    }
    return -1;
}

// Part 1 (Nico)
long long part1(const vector<vector<int>>& adj, const string& seq)
{
    long long total = 0;
    int actual = aIndex('r');

    for (char c : seq)
    {
        int dest = aIndex(c);
        if (dest == -1) continue;
        total += distBFS(adj, actual, dest);
        actual = dest;
    }
    return total;
}

// Part 2 (Jordi): agafar sempre el color que quede mes lluny
long long part2(const vector<vector<int>>& adj, const string& seq)
{
    vector<int> freq(NCOL, 0);
    int queden = 0;

    for (char c : seq)
    {
        int idx = aIndex(c);
        if (idx != -1)
        {
            freq[idx]++;
            queden++;
        }
    }

    long long total = 0;
    int actual = aIndex('r');

    while (queden > 0)
    {
        int millor = -1;
        int maxD = -1;

        for (int c = 0; c < NCOL; c++)
        {
            if (freq[c] > 0)
            {
                int d = distBFS(adj, actual, c);
                if (d > maxD)
                {
                    maxD = d;
                    millor = c;
                }
            }
        }

        total += maxD;
        actual = millor;
        freq[millor]--;
        queden--;
    }
    return total;
}

int main(int argc, char* argv[])
{
    string ruta = (argc > 1) ? argv[1] : "input.txt";
    ifstream f(ruta);
    if (!f.is_open())
    {
        cerr << "No s'ha pogut obrir " << ruta << "\n";
        return 1;
    }

    string seq, linia;
    while (getline(f, linia))
    {
        seq += linia;
    }

    vector<vector<int>> adj(NCOL);
    for (int i = 0; i < NCOL; i++)
    {
        adj[i].push_back((i + 1) % NCOL);
    }

    cout << "Parte 1: " << part1(adj, seq) << "\n";
    cout << "Parte 2: " << part2(adj, seq) << "\n";

    return 0;
}