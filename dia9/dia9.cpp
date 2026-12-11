#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <cstdlib>

using namespace std;

// 0: dalt, 1: baix, 2: esquerra, 3: dreta
const int DF[4] = {-1, 1, 0, 0};
const int DC[4] = {0, 0, -1, 1};
const int OPOSTA[4] = {1, 0, 3, 2};

struct Assignacio {
    int u, d, val;
};

struct Estat {
    vector<int> aresta; // -1 desconeguda, 0 bloquejada, 1 connectada
    vector<int> grau1;
    vector<int> grau0;
    vector<int> altreExtrem;
    vector<int> tamComp;
};

class Placa {
private:
    int F, C, totalPistes;
    vector<string> tauler;
    vector<bool> esMur;
    unordered_map<char, int> aMascara;
    unordered_map<int, char> aPista;
    unordered_map<char, long long> tempsBase;

    Estat estatBuit() const {
        int n = F * C;
        Estat st;
        st.aresta.assign(n * 4, -1);
        st.grau1.assign(n, 0);
        st.grau0.assign(n, 0);
        st.altreExtrem.resize(n);
        st.tamComp.assign(n, 1);
        for (int i = 0; i < n; i++) st.altreExtrem[i] = i;
        return st;
    }

    // Propaga les restriccions de grau 2 i evita tancar subcicles massa prompte
    bool propagar(Estat& st, queue<Assignacio>& qArestes, queue<int>& qCeldes, bool unicCicle) const {
        while (!qArestes.empty() || !qCeldes.empty()) {
            while (!qArestes.empty()) {
                Assignacio a = qArestes.front();
                qArestes.pop();

                int u = a.u, d = a.d, val = a.val;
                int actual = st.aresta[u * 4 + d];
                if (actual == val) continue;
                if (actual != -1) return false;

                int f = u / C, c = u % C;
                int nf = f + DF[d], nc = c + DC[d];
                bool veiValid = (nf >= 0 && nf < F && nc >= 0 && nc < C) && !esMur[nf * C + nc];

                if (!veiValid) {
                    if (val == 1) return false;
                    st.aresta[u * 4 + d] = 0;
                    if (++st.grau0[u] > 2) return false;
                    qCeldes.push(u);
                    continue;
                }

                int v = nf * C + nc;
                int op = OPOSTA[d];
                if (st.aresta[v * 4 + op] != -1 && st.aresta[v * 4 + op] != val) return false;

                st.aresta[u * 4 + d] = val;
                st.aresta[v * 4 + op] = val;

                if (val == 0) {
                    if (++st.grau0[u] > 2 || ++st.grau0[v] > 2) return false;
                } else {
                    if (++st.grau1[u] > 2 || ++st.grau1[v] > 2) return false;

                    if (unicCicle) {
                        if (st.altreExtrem[u] == v) {
                            if (st.tamComp[u] < totalPistes) return false;
                        } else {
                            int eu = st.altreExtrem[u];
                            int ev = st.altreExtrem[v];
                            int tam = st.tamComp[u] + st.tamComp[v];
                            st.altreExtrem[eu] = ev;
                            st.altreExtrem[ev] = eu;
                            st.tamComp[eu] = tam;
                            st.tamComp[ev] = tam;

                            if (tam < totalPistes) {
                                int feu = eu / C, ceu = eu % C;
                                int fev = ev / C, cev = ev % C;
                                if (abs(feu - fev) + abs(ceu - cev) == 1) {
                                    for (int k = 0; k < 4; k++) {
                                        if (feu + DF[k] == fev && ceu + DC[k] == cev) {
                                            if (st.aresta[eu * 4 + k] == -1) {
                                                qArestes.push({eu, k, 0});
                                            }
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }

                qCeldes.push(u);
                qCeldes.push(v);
            }

            while (!qCeldes.empty()) {
                int u = qCeldes.front();
                qCeldes.pop();

                if (st.grau1[u] == 2 && st.grau0[u] < 2) {
                    for (int d = 0; d < 4; d++) {
                        if (st.aresta[u * 4 + d] == -1) qArestes.push({u, d, 0});
                    }
                } else if (st.grau0[u] == 2 && st.grau1[u] < 2) {
                    for (int d = 0; d < 4; d++) {
                        if (st.aresta[u * 4 + d] == -1) qArestes.push({u, d, 1});
                    }
                }
            }
        }
        return true;
    }

    bool inicialitzar(Estat& st, bool unicCicle) const {
        queue<Assignacio> qA;
        queue<int> qC;

        for (int f = 0; f < F; f++) {
            for (int c = 0; c < C; c++) {
                int u = f * C + c;
                if (esMur[u]) continue;

                for (int d = 0; d < 4; d++) {
                    int nf = f + DF[d], nc = c + DC[d];
                    if (nf < 0 || nf >= F || nc < 0 || nc >= C || esMur[nf * C + nc]) {
                        qA.push({u, d, 0});
                    }
                }

                auto it = aMascara.find(tauler[f][c]);
                if (it != aMascara.end()) {
                    int mask = it->second;
                    for (int d = 0; d < 4; d++) {
                        qA.push({u, d, (mask >> d) & 1});
                    }
                }
            }
        }
        return propagar(st, qA, qC, unicCicle);
    }

    // DFS per a vore si el graf encara es biconnex (poda)
    void dfsPoda(const Estat& st, int u, int pare, vector<int>& disc, vector<int>& low,
                 int& temps, int& vistos, bool& mal) const {
        disc[u] = low[u] = temps++;
        vistos++;
        int fills = 0;
        int f = u / C, c = u % C;

        for (int d = 0; d < 4; d++) {
            if (st.aresta[u * 4 + d] == 0) continue;
            int nf = f + DF[d], nc = c + DC[d];
            if (nf < 0 || nf >= F || nc < 0 || nc >= C) continue;
            int v = nf * C + nc;
            if (esMur[v]) continue;

            if (disc[v] == -1) {
                fills++;
                dfsPoda(st, v, u, disc, low, temps, vistos, mal);
                if (mal) return;
                low[u] = min(low[u], low[v]);
                if (pare != -1 && low[v] >= disc[u]) {
                    mal = true;
                    return;
                }
            } else if (v != pare) {
                low[u] = min(low[u], disc[v]);
            }
        }
        if (pare == -1 && fills > 1) mal = true;
    }

    bool esBiconnex(const Estat& st) const {
        if (totalPistes <= 2) return true;
        int n = F * C;
        int ini = -1;
        for (int u = 0; u < n; u++) {
            if (!esMur[u]) { ini = u; break; }
        }
        if (ini == -1) return true;

        vector<int> disc(n, -1), low(n, -1);
        int temps = 0, vistos = 0;
        bool mal = false;
        dfsPoda(st, ini, -1, disc, low, temps, vistos, mal);
        return !mal && (vistos == totalPistes);
    }

    // Backtracking triant primer l'aresta mes restringida
    bool backtrack(Estat& st, Estat& sol) const {
        int n = F * C;
        int millorU = -1, millorD = -1;
        int millorMin = 99, millorSuma = 99, millorG1 = -1;

        for (int u = 0; u < n; u++) {
            if (esMur[u]) continue;
            int lliuresU = 4 - st.grau1[u] - st.grau0[u];
            if (lliuresU == 0) continue;

            int f = u / C, c = u % C;
            int dirs[2] = {1, 3}; // nomes baix i dreta per a no repetir arestes
            for (int k = 0; k < 2; k++) {
                int d = dirs[k];
                if (st.aresta[u * 4 + d] != -1) continue;
                int v = (f + DF[d]) * C + (c + DC[d]);
                int lliuresV = 4 - st.grau1[v] - st.grau0[v];

                int m = min(lliuresU, lliuresV);
                int s = lliuresU + lliuresV;
                int g1 = st.grau1[u] + st.grau1[v];

                if (m < millorMin ||
                    (m == millorMin && s < millorSuma) ||
                    (m == millorMin && s == millorSuma && g1 > millorG1)) {
                    millorU = u;
                    millorD = d;
                    millorMin = m;
                    millorSuma = s;
                    millorG1 = g1;
                }
            }
        }

        if (millorU == -1) {
            sol = st;
            return true;
        }

        if (!esBiconnex(st)) return false;

        // Provem connectant l'aresta
        Estat copia = st;
        queue<Assignacio> qA1;
        queue<int> qC1;
        qA1.push({millorU, millorD, 1});
        if (propagar(copia, qA1, qC1, true) && backtrack(copia, sol)) {
            return true;
        }

        // Provem bloquejant-la
        queue<Assignacio> qA2;
        queue<int> qC2;
        qA2.push({millorU, millorD, 0});
        if (propagar(st, qA2, qC2, true) && backtrack(st, sol)) {
            return true;
        }

        return false;
    }

    long long calcularTemps(const Estat& st) const {
        long long total = 0;
        for (int f = 0; f < F; f++) {
            for (int c = 0; c < C; c++) {
                int u = f * C + c;
                if (esMur[u] || st.grau1[u] != 2 || st.grau0[u] != 2) continue;

                int mask = 0;
                for (int d = 0; d < 4; d++) {
                    if (st.aresta[u * 4 + d] == 1) mask |= (1 << d);
                }

                auto it = aPista.find(mask);
                if (it != aPista.end()) {
                    long long factor = 1LL + f + 1000LL * c;
                    total += tempsBase.at(it->second) * factor;
                }
            }
        }
        return total;
    }

public:
    Placa(const vector<string>& grid) : tauler(grid) {
        F = tauler.size();
        C = (F > 0) ? tauler[0].size() : 0;
        totalPistes = 0;
        esMur.assign(F * C, false);

        aMascara['|'] = (1 << 0) | (1 << 1);
        aMascara['-'] = (1 << 2) | (1 << 3);
        aMascara['F'] = (1 << 1) | (1 << 3);
        aMascara['7'] = (1 << 1) | (1 << 2);
        aMascara['L'] = (1 << 0) | (1 << 3);
        aMascara['J'] = (1 << 0) | (1 << 2);

        for (const auto& par : aMascara) aPista[par.second] = par.first;

        tempsBase['|'] = 2;
        tempsBase['-'] = 3;
        tempsBase['F'] = 5;
        tempsBase['7'] = 7;
        tempsBase['L'] = 11;
        tempsBase['J'] = 13;

        for (int f = 0; f < F; f++) {
            for (int c = 0; c < C; c++) {
                if (tauler[f][c] == '#') esMur[f * C + c] = true;
                else totalPistes++;
            }
        }
    }

    long long resoldrePart1() const {
        Estat st = estatBuit();
        inicialitzar(st, false);
        return calcularTemps(st);
    }

    long long resoldrePart2() const {
        Estat st = estatBuit();
        Estat sol;
        if (inicialitzar(st, true) && backtrack(st, sol)) {
            return calcularTemps(sol);
        }
        return -1;
    }
};

int main(int argc, char* argv[]) {
    string ruta = (argc > 1) ? argv[1] : "input.txt";
    ifstream in(ruta);
    if (!in.is_open()) {
        cerr << "No s'ha pogut obrir " << ruta << "\n";
        return 1;
    }

    vector<string> grid;
    string linia;
    while (getline(in, linia)) {
        if (!linia.empty() && linia.back() == '\r') linia.pop_back();
        if (!linia.empty()) grid.push_back(linia);
    }

    Placa placa(grid);
    cout << "Part 1: " << placa.resoldrePart1() << "\n";
    cout << "Part 2: " << placa.resoldrePart2() << "\n";

    return 0;
}