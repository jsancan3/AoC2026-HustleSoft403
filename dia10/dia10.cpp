#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <climits>

using namespace std;

typedef unsigned __int128 u128;

const long long INF = 1000000000000LL;
const int DX[4] = {-1, 1, 0, 0};
const int DY[4] = {0, 0, -1, 1};

struct Regio
{
    vector<string> mapa;
    int H = 0, W = 0;
    vector<int> robots;
    vector<int> refugis;
    vector<int> seg;
    vector<char> mur;
};

struct NodeAStar
{
    int f, g;
    string clau;
};

struct CompAStar
{
    bool operator()(const NodeAStar& a, const NodeAStar& b) const
    {
        if (a.f != b.f) return a.f > b.f;
        return a.g < b.g;
    }
};

string aText(u128 x)
{
    if (x == 0) return "0";
    string s;
    while (x > 0)
    {
        s.push_back(char('0' + (int)(x % 10)));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    return s;
}

void prepararRegio(Regio& r)
{
    size_t ample = 0;
    for (const string& fila : r.mapa) ample = max(ample, fila.size());
    for (string& fila : r.mapa) fila.resize(ample, '#');

    r.H = r.mapa.size();
    r.W = ample;
    int tot = r.H * r.W;

    r.mur.assign(tot, 0);
    r.robots.clear();
    r.refugis.clear();

    for (int i = 0; i < r.H; i++)
    {
        for (int j = 0; j < r.W; j++)
        {
            int id = i * r.W + j;
            char c = r.mapa[i][j];
            if (c == '#') r.mur[id] = 1;
            else if (c == '@') r.robots.push_back(id);
            else if (c == 'S') r.refugis.push_back(id);
        }
    }

    r.seg.assign(tot * 4, 0);
    for (int i = 0; i < r.H; i++)
    {
        for (int j = 0; j < r.W; j++)
        {
            int id = i * r.W + j;
            for (int k = 0; k < 4; k++)
            {
                int ni = i + DX[k], nj = j + DY[k];
                if (ni < 0 || nj < 0 || ni >= r.H || nj >= r.W || r.mur[ni * r.W + nj])
                    r.seg[id * 4 + k] = id;
                else
                    r.seg[id * 4 + k] = ni * r.W + nj;
            }
        }
    }
}

vector<int> bfs(const Regio& r, const vector<int>& inicis)
{
    vector<int> dist(r.H * r.W, -1);
    queue<int> q;

    for (int s : inicis)
    {
        dist[s] = 0;
        q.push(s);
    }

    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int k = 0; k < 4; k++)
        {
            int v = r.seg[u * 4 + k];
            if (v != u && dist[v] < 0)
            {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

// Algoritme hungares per a assignacio minima de robots a refugis
long long hungares(const vector<vector<long long>>& cost, int n, int m)
{
    vector<long long> u(n + 1, 0), v(m + 1, 0);
    vector<int> p(m + 1, 0), cami(m + 1, 0);

    for (int i = 1; i <= n; i++)
    {
        p[0] = i;
        int j0 = 0;
        vector<long long> minv(m + 1, LLONG_MAX);
        vector<char> usat(m + 1, 0);

        do
        {
            usat[j0] = 1;
            int i0 = p[j0];
            int j1 = 0;
            long long delta = LLONG_MAX;

            for (int j = 1; j <= m; j++)
            {
                if (usat[j]) continue;
                long long cur = cost[i0 - 1][j - 1] - u[i0] - v[j];
                if (cur < minv[j])
                {
                    minv[j] = cur;
                    cami[j] = j0;
                }
                if (minv[j] < delta)
                {
                    delta = minv[j];
                    j1 = j;
                }
            }

            for (int j = 0; j <= m; j++)
            {
                if (usat[j])
                {
                    u[p[j]] += delta;
                    v[j] -= delta;
                }
                else
                {
                    minv[j] -= delta;
                }
            }
            j0 = j1;
        } while (p[j0] != 0);

        do
        {
            int j1 = cami[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }

    long long total = 0;
    for (int j = 1; j <= m; j++)
    {
        if (p[j] != 0) total += cost[p[j] - 1][j - 1];
    }
    return total;
}

long long resoldrePart1(const Regio& r)
{
    int n = r.robots.size();
    int m = r.refugis.size();
    if (n > m) return -1;

    vector<vector<long long>> cost(n, vector<long long>(m, INF));
    for (int i = 0; i < n; i++)
    {
        vector<int> d = bfs(r, {r.robots[i]});
        for (int j = 0; j < m; j++)
        {
            if (d[r.refugis[j]] >= 0) cost[i][j] = d[r.refugis[j]];
        }
    }

    long long res = hungares(cost, n, m);
    return (res >= INF) ? -1 : res;
}

// Mou tots els robots a la vegada en direccio k (els de davant primer per a no xocar)
bool moure(const Regio& r, vector<int>& pos, int k, vector<char>& ocupat)
{
    int n = pos.size();
    vector<int> ordre(n), clau(n);

    for (int i = 0; i < n; i++)
    {
        ordre[i] = i;
        clau[i] = (pos[i] / r.W) * DX[k] + (pos[i] % r.W) * DY[k];
        ocupat[pos[i]] = 1;
    }

    sort(ordre.begin(), ordre.end(), [&](int a, int b) { return clau[a] > clau[b]; });

    bool canvi = false;
    for (int idx : ordre)
    {
        int dest = r.seg[pos[idx] * 4 + k];
        if (dest != pos[idx] && !ocupat[dest])
        {
            ocupat[pos[idx]] = 0;
            ocupat[dest] = 1;
            pos[idx] = dest;
            canvi = true;
        }
    }
    for (int i = 0; i < n; i++) ocupat[pos[i]] = 0;

    if (!canvi) return false;
    sort(pos.begin(), pos.end());
    return true;
}

// Guardem cada posicio en 2 bytes per a no gastar tanta RAM en el map
string codificar(const vector<int>& v)
{
    string s(v.size() * 2, '\0');
    for (size_t i = 0; i < v.size(); i++)
    {
        s[2 * i] = (char)(v[i] & 255);
        s[2 * i + 1] = (char)((v[i] >> 8) & 255);
    }
    return s;
}

void decodificar(const string& s, vector<int>& v)
{
    v.resize(s.size() / 2);
    for (size_t i = 0; i < v.size(); i++)
    {
        v[i] = (unsigned char)s[2 * i] | ((unsigned char)s[2 * i + 1] << 8);
    }
}

// A* en l'espai d'estats dels robots
long long resoldrePart2(const Regio& r)
{
    int n = r.robots.size();
    if (n > (int)r.refugis.size() || r.H * r.W >= 65536) return -1;

    vector<int> distRef = bfs(r, r.refugis);
    vector<int> ini = r.robots;
    sort(ini.begin(), ini.end());

    for (int c : ini)
    {
        if (distRef[c] < 0) return -1;
    }

    auto heur = [&](const vector<int>& v)
    {
        int h = 0;
        for (int c : v) h = max(h, distRef[c]);
        return h;
    };

    vector<char> ocupat(r.H * r.W, 0);
    unordered_map<string, int> millorG;
    priority_queue<NodeAStar, vector<NodeAStar>, CompAStar> pq;

    string codIni = codificar(ini);
    millorG[codIni] = 0;
    pq.push({heur(ini), 0, codIni});

    vector<int> actual;
    while (!pq.empty())
    {
        NodeAStar cur = pq.top();
        pq.pop();

        auto it = millorG.find(cur.clau);
        if (it != millorG.end() && it->second < cur.g) continue;

        decodificar(cur.clau, actual);
        if (heur(actual) == 0) return cur.g;

        for (int k = 0; k < 4; k++)
        {
            vector<int> sig = actual;
            if (!moure(r, sig, k, ocupat)) continue;

            int ng = cur.g + 1;
            string codSig = codificar(sig);
            auto jt = millorG.find(codSig);
            if (jt != millorG.end() && jt->second <= ng) continue;

            millorG[codSig] = ng;
            pq.push({ng + heur(sig), ng, codSig});
        }
    }
    return -1;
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

    vector<Regio> regions;
    Regio actual;
    string linia;
    bool oberta = false;

    while (getline(f, linia))
    {
        while (!linia.empty() && (linia.back() == '\r' || linia.back() == ' ' || linia.back() == '\t'))
            linia.pop_back();

        if (linia.empty())
        {
            if (oberta)
            {
                prepararRegio(actual);
                regions.push_back(actual);
                actual = Regio();
                oberta = false;
            }
        }
        else
        {
            oberta = true;
            actual.mapa.push_back(linia);
        }
    }
    if (oberta)
    {
        prepararRegio(actual);
        regions.push_back(actual);
    }

    u128 prod1 = 1, prod2 = 1;
    for (size_t i = 0; i < regions.size(); i++)
    {
        long long c1 = resoldrePart1(regions[i]);
        long long c2 = resoldrePart2(regions[i]);
        prod1 *= (u128)c1;
        prod2 *= (u128)c2;
    }

    cout << "Parte 1: " << aText(prod1) << "\n";
    cout << "Parte 2: " << aText(prod2) << "\n";

    return 0;
}