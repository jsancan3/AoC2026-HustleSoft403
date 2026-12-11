#include <algorithm>
#include <cassert>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

enum class TipoOp {
    SUMAR,
    RESTAR_DE,
    INVALIDA
};

enum class Condicion {
    NINGUNA,
    MENOR_QUE,
    MAYOR_QUE
};

struct Instruccion {
    TipoOp op = TipoOp::INVALIDA;
    long long x = 0;
    Condicion cond = Condicion::NINGUNA;
    long long y = 0;
};

struct Intervalo {
    __int128 l;
    __int128 r;

    bool operator<(const Intervalo& otro) const {
        if (l != otro.l) return l < otro.l;
        return r < otro.r;
    }
};

std::string limpiarEspacios(const std::string& s) {
    std::size_t ini = 0;
    while (ini < s.size() && std::isspace(static_cast<unsigned char>(s[ini]))) {
        ++ini;
    }
    std::size_t fin = s.size();
    while (fin > ini && std::isspace(static_cast<unsigned char>(s[fin - 1]))) {
        --fin;
    }
    return s.substr(ini, fin - ini);
}

bool parsearInstruccion(const std::string& lineaOriginal, Instruccion& out) {
    std::string linea = limpiarEspacios(lineaOriginal);
    if (linea.empty()) return false;

    Condicion cond = Condicion::NINGUNA;
    long long y = 0;
    std::string parteInst = linea;

    std::size_t posIf = linea.find("if");
    if (posIf != std::string::npos) {
        parteInst = limpiarEspacios(linea.substr(0, posIf));
        std::string parteCond = linea.substr(posIf + 2);

        std::size_t posMenor = parteCond.find('<');
        std::size_t posMayor = parteCond.find('>');
        if (posMenor != std::string::npos) {
            cond = Condicion::MENOR_QUE;
            y = std::stoll(limpiarEspacios(parteCond.substr(posMenor + 1)));
        } else if (posMayor != std::string::npos) {
            cond = Condicion::MAYOR_QUE;
            y = std::stoll(limpiarEspacios(parteCond.substr(posMayor + 1)));
        } else {
            return false;
        }
    }

    std::string compacta;
    for (char ch : parteInst) {
        if (!std::isspace(static_cast<unsigned char>(ch))) {
            compacta.push_back(ch);
        }
    }

    if (compacta.rfind("acc=", 0) != 0) return false;
    std::string rhs = compacta.substr(4);

    out.cond = cond;
    out.y = y;

    if (rhs.rfind("acc+", 0) == 0) {
        out.op = TipoOp::SUMAR;
        out.x = std::stoll(rhs.substr(4));
        return true;
    }

    std::size_t posMenosAcc = rhs.find("-acc");
    if (posMenosAcc != std::string::npos && posMenosAcc > 0) {
        out.op = TipoOp::RESTAR_DE;
        out.x = std::stoll(rhs.substr(0, posMenosAcc));
        return true;
    }

    return false;
}

std::vector<Instruccion> cargarPrograma(std::istream& entrada) {
    std::vector<Instruccion> prog;
    std::string linea;
    while (std::getline(entrada, linea)) {
        Instruccion inst;
        if (parsearInstruccion(linea, inst)) {
            prog.push_back(inst);
        }
    }
    return prog;
}

long long ejecutarPrograma(const std::vector<Instruccion>& programa, long long valorInicial) {
    long long acc = valorInicial;
    for (const Instruccion& inst : programa) {
        bool cumple = true;
        if (inst.cond == Condicion::MENOR_QUE) cumple = (acc < inst.y);
        else if (inst.cond == Condicion::MAYOR_QUE) cumple = (acc > inst.y);

        if (!cumple) continue;

        if (inst.op == TipoOp::SUMAR) acc = acc + inst.x;
        else if (inst.op == TipoOp::RESTAR_DE) acc = inst.x - acc;
    }
    return acc;
}

std::vector<Intervalo> fusionarIntervalos(std::vector<Intervalo>& lista) {
    if (lista.empty()) return {};
    std::sort(lista.begin(), lista.end());

    std::vector<Intervalo> res;
    res.push_back(lista[0]);

    for (std::size_t i = 1; i < lista.size(); ++i) {
        if (lista[i].l <= res.back().r + 1) {
            if (lista[i].r > res.back().r) {
                res.back().r = lista[i].r;
            }
        } else {
            res.push_back(lista[i]);
        }
    }
    return res;
}

std::string toString128(__int128 n) {
    if (n == 0) return "0";
    bool neg = n < 0;
    if (neg) n = -n;
    std::string s;
    while (n > 0) {
        s.push_back(static_cast<char>('0' + (n % 10)));
        n /= 10;
    }
    if (neg) s.push_back('-');
    std::reverse(s.begin(), s.end());
    return s;
}

__int128 contarUbicacionesValidas(const std::vector<Instruccion>& programa, long long itemObjetivo) {
    const __int128 INF = static_cast<__int128>(1) << 100;
    std::vector<Intervalo> actuales = {{itemObjetivo, itemObjetivo}};

    for (std::size_t idx = programa.size(); idx > 0; --idx) {
        const Instruccion& inst = programa[idx - 1];
        std::vector<Intervalo> previos;
        previos.reserve(actuales.size() * 2);

        __int128 x = inst.x;
        __int128 y = inst.y;

        for (const Intervalo& iv : actuales) {
            // Preimagen del intervalo bajo la operacion inversa
            __int128 pL = (inst.op == TipoOp::SUMAR) ? (iv.l - x) : (x - iv.r);
            __int128 pR = (inst.op == TipoOp::SUMAR) ? (iv.r - x) : (x - iv.l);

            if (inst.cond == Condicion::NINGUNA) {
                previos.push_back({pL, pR});
            } else if (inst.cond == Condicion::MENOR_QUE) {
                // Rama 1: se cumplia acc < Y
                __int128 r1L = std::max(pL, -INF);
                __int128 r1R = std::min(pR, y - 1);
                if (r1L <= r1R) previos.push_back({r1L, r1R});

                // Rama 2: no se cumplia (acc >= Y), acc no cambia
                __int128 r2L = std::max(iv.l, y);
                __int128 r2R = std::min(iv.r, INF);
                if (r2L <= r2R) previos.push_back({r2L, r2R});
            } else if (inst.cond == Condicion::MAYOR_QUE) {
                // Rama 1: se cumplia acc > Y
                __int128 r1L = std::max(pL, y + 1);
                __int128 r1R = std::min(pR, INF);
                if (r1L <= r1R) previos.push_back({r1L, r1R});

                // Rama 2: no se cumplia (acc <= Y), acc no cambia
                __int128 r2L = std::max(iv.l, -INF);
                __int128 r2R = std::min(iv.r, y);
                if (r2L <= r2R) previos.push_back({r2L, r2R});
            }
        }

        actuales = fusionarIntervalos(previos);
        if (actuales.empty()) break;
    }

    __int128 total = 0;
    for (const Intervalo& iv : actuales) {
        total += (iv.r - iv.l + 1);
    }
    return total;
}

void ejecutarPruebas() {
    std::istringstream ejemplo(
        "acc = acc + 48 if acc < 460\n"
        "acc = 1538 - acc\n"
        "acc = 2109 - acc if acc > 1055\n"
        "acc = acc + 513\n"
        "acc = acc + -8 if acc > 1554\n"
        "acc = 3937 - acc\n"
        "acc = 4773 - acc if acc > 2385\n"
        "acc = acc + 1 if acc > 2380\n"
        "acc = 4765 - acc if acc < 2382\n"
        "acc = acc + -1 if acc < 2384\n"
        "acc = 4769 - acc if acc < 2385\n"
        "acc = acc + -359\n"
    );

    auto progEjemplo = cargarPrograma(ejemplo);
    assert(ejecutarPrograma(progEjemplo, 2026LL) == 3545LL);
    assert(contarUbicacionesValidas(progEjemplo, 2026LL) == 40);
}

int main(int argc, char* argv[]) {
    ejecutarPruebas();

    std::string ruta = (argc > 1) ? argv[1] : "input.txt";
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        std::cerr << "Error: no se pudo abrir '" << ruta << "'\n";
        return 1;
    }

    auto programa = cargarPrograma(archivo);
    std::cout << "Resultado Parte 1: " << ejecutarPrograma(programa, 2026LL) << "\n";
    std::cout << "Resultado Parte 2: " << toString128(contarUbicacionesValidas(programa, 2026LL)) << "\n";
    return 0;
}
