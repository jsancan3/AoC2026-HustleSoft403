#include <iostream>
#include <fstream>
#include <string>

// Busqueda binaria + recursion para sacar el caracter en la posicion idx sin construir la cadena
char buscarCaracter(const std::string& semilla, unsigned long long idx) {
    unsigned long long n0 = semilla.size();
    if (idx < n0) {
        return semilla[idx];
    }

    unsigned long long desp = idx - n0;
    unsigned long long ini = 1;
    unsigned long long fin = 5000000000ULL;
    unsigned long long k = 1;

    while (ini <= fin) {
        unsigned long long mid = ini + (fin - ini) / 2;
        __int128 suma = (__int128)mid * (mid - 1) / 2;
        if (suma <= (__int128)desp) {
            k = mid;
            ini = mid + 1;
        } else {
            fin = mid - 1;
        }
    }

    unsigned long long lonAnt = n0 + (unsigned long long)((__int128)k * (k - 1) / 2);
    unsigned long long offset = idx - lonAnt;
    unsigned long long idxAnterior = (2ULL * k - 2ULL) - offset;

    return buscarCaracter(semilla, idxAnterior);
}

std::string sacarPassword(const std::string& semilla, unsigned long long inicio, int longitud) {
    std::string res;
    for (int i = 0; i < longitud; i++) {
        res.push_back(buscarCaracter(semilla, inicio - 1 + i));
    }
    return res;
}

int main(int argc, char* argv[]) {
    std::string ruta = (argc > 1) ? argv[1] : "input.txt";
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        std::cerr << "No se pudo abrir " << ruta << "\n";
        return 1;
    }

    std::string semilla;
    unsigned long long inicioPass = 0;
    int lonPass = 0;

    std::string linea;
    while (std::getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        size_t pos = linea.find(':');
        if (pos == std::string::npos) continue;

        std::string clave = linea.substr(0, pos);
        std::string valor = linea.substr(pos + 1);
        size_t p = valor.find_first_not_of(" \t");
        if (p != std::string::npos) valor = valor.substr(p);

        if (clave == "Seed") semilla = valor;
        else if (clave == "Password start") inicioPass = std::stoull(valor);
        else if (clave == "Password length") lonPass = std::stoi(valor);
    }

    unsigned long long OFFSET = 100000000000000ULL;

    std::cout << "Parte 1: " << sacarPassword(semilla, inicioPass, lonPass) << "\n";
    std::cout << "Parte 2: " << sacarPassword(semilla, inicioPass + OFFSET, lonPass) << "\n";

    return 0;
}