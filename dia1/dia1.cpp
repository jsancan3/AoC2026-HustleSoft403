#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include "ABB.h"

using namespace std;

bool ordena(const Registre& r1, const Registre& r2) {
    return r1.vegades < r2.vegades;
}

int main(int argc, char* argv[]) {
    string nom = "input.txt";
    if (argc > 1) {
        nom = argv[1];
    }

    ifstream f(nom);
    if (!f.is_open()) {
        cerr << "No s'ha pogut obrir " << nom << endl;
        return 1;
    }

    ABB arbre;
    long long x;
    while (f >> x) {
        arbre.inserir(x);
    }
    f.close();

    vector<Registre> regs;
    arbre.obtenirRegistres(regs);

    if (regs.size() < 3) {
        cerr << "Falten IDs distints al fitxer" << endl;
        return 1;
    }

    sort(regs.begin(), regs.end(), ordena);

    int tam = regs.size();
    long long p1 = regs[tam - 1].id * regs[tam - 2].id * regs[tam - 3].id;
    long long p2 = regs[0].id * regs[1].id * regs[2].id;

    cout << "Part 1: " << p1 << endl;
    cout << "Part 2: " << p2 << endl;

    return 0;
}
