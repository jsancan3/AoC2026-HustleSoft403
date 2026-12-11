#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

struct Registre {
    long long id;
    int vegades;
};

// Mescla dos meitats ordenades de menor a major
void mergeIds(vector<long long>& v, int esq, int mig, int dre) {
    int n1 = mig - esq + 1;
    int n2 = dre - mig;

    vector<long long> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = v[esq + i];
    for (int j = 0; j < n2; j++) R[j] = v[mig + 1 + j];

    int i = 0, j = 0, k = esq;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            v[k++] = L[i++];
        } else {
            v[k++] = R[j++];
        }
    }
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];
}

void mergeSortIds(vector<long long>& v, int esq, int dre) {
    if (esq >= dre) return;
    int mig = esq + (dre - esq) / 2;
    mergeSortIds(v, esq, mig);
    mergeSortIds(v, mig + 1, dre);
    mergeIds(v, esq, mig, dre);
}

// Segon mergesort per a ordenar per frequencia
void mergeFreq(vector<Registre>& v, int esq, int mig, int dre) {
    int n1 = mig - esq + 1;
    int n2 = dre - mig;

    vector<Registre> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = v[esq + i];
    for (int j = 0; j < n2; j++) R[j] = v[mig + 1 + j];

    int i = 0, j = 0, k = esq;
    while (i < n1 && j < n2) {
        if (L[i].vegades <= R[j].vegades) {
            v[k++] = L[i++];
        } else {
            v[k++] = R[j++];
        }
    }
    while (i < n1) v[k++] = L[i++];
    while (j < n2) v[k++] = R[j++];
}

void mergeSortFreq(vector<Registre>& v, int esq, int dre) {
    if (esq >= dre) return;
    int mig = esq + (dre - esq) / 2;
    mergeSortFreq(v, esq, mig);
    mergeSortFreq(v, mig + 1, dre);
    mergeFreq(v, esq, mig, dre);
}

int main(int argc, char* argv[]) {
    string fitxer = (argc > 1) ? argv[1] : "input.txt";
    ifstream in(fitxer);
    if (!in.is_open()) {
        cerr << "No s'ha pogut obrir " << fitxer << "\n";
        return 1;
    }

    vector<long long> ids;
    long long x;
    while (in >> x) {
        ids.push_back(x);
    }

    if ((int)ids.size() < 3) return 1;

    // 1. Ordenem tots els IDs en O(n log n)
    mergeSortIds(ids, 0, (int)ids.size() - 1);

    // 2. Comptem quants n'hi ha de cada
    vector<Registre> llista;
    long long actual = ids[0];
    int compt = 1;

    for (int i = 1; i < (int)ids.size(); i++) {
        if (ids[i] == actual) {
            compt++;
        } else {
            llista.push_back({actual, compt});
            actual = ids[i];
            compt = 1;
        }
    }
    llista.push_back({actual, compt});

    // 3. Ordenem per frequencia de menor a major
    mergeSortFreq(llista, 0, (int)llista.size() - 1);

    int m = (int)llista.size();
    long long part1 = llista[m - 1].id * llista[m - 2].id * llista[m - 3].id;
    long long part2 = llista[0].id * llista[1].id * llista[2].id;

    cout << "Part 1: " << part1 << "\n";
    cout << "Part 2: " << part2 << "\n";

    return 0;
}