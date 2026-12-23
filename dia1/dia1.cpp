#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "ABB.h"

using namespace std;

bool compararVegades(const Registre& a, const Registre& b) {
    return a.vegades < b.vegades;
}

int main(int argc, char* argv[]) {
    string nomFitxer = (argc > 1) ? argv[1] : "input.txt";
    ifstream fitxer(nomFitxer);
    if (!fitxer.is_open()) {
        cerr << "No s'ha pogut obrir " << nomFitxer << endl;
        return 1;
    }

    ABB arbre;
    long long id;
    while (fitxer >> id) {
        arbre.inserir(id);
    }
    fitxer.close();

    vector<Registre> llista;
    arbre.obtenirRegistres(llista);
    if (llista.size() < 3) {
        cerr << "Falten IDs distints al fitxer" << endl;
        return 1;
    }

    sort(llista.begin(), llista.end(), compararVegades);

    size_t n = llista.size();
    long long part1 = llista[n - 1].id * llista[n - 2].id * llista[n - 3].id;
    long long part2 = llista[0].id * llista[1].id * llista[2].id;

    cout << "Part 1: " << part1 << endl;
    cout << "Part 2: " << part2 << endl;

    return 0;
}
