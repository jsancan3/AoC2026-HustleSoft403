#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <unordered_map>
#include <utility>

struct Punto {
    long long x;
    long long y;
};

struct ReglaMedio {
    std::string centro;
    std::string a;
    std::string b;
};

// Union-Find con desplazamientos relativos (x, y) respecto a la raiz de cada componente
struct Conjuntos {
    std::unordered_map<std::string, std::string> padre;
    std::unordered_map<std::string, Punto> offset;
    std::unordered_map<std::string, bool> conocido;
    std::unordered_map<std::string, Punto> valorRaiz;

    std::string buscar(const std::string& u) {
        if (!padre.count(u)) {
            padre[u] = u;
            offset[u] = {0, 0};
            return u;
        }
        if (padre[u] == u) return u;

        std::string r = buscar(padre[u]);
        offset[u].x += offset[padre[u]].x;
        offset[u].y += offset[padre[u]].y;
        padre[u] = r;
        return r;
    }

    bool tieneCoord(const std::string& u) {
        return conocido[buscar(u)];
    }

    Punto obtenerCoord(const std::string& u) {
        std::string r = buscar(u);
        return {valorRaiz[r].x + offset[u].x, valorRaiz[r].y + offset[u].y};
    }

    bool fijarCoord(const std::string& u, Punto p) {
        std::string r = buscar(u);
        if (conocido[r]) return false;
        conocido[r] = true;
        valorRaiz[r] = {p.x - offset[u].x, p.y - offset[u].y};
        return true;
    }

    bool unir(const std::string& u, const std::string& v, Punto diff) {
        std::string ru = buscar(u);
        std::string rv = buscar(v);
        if (ru == rv) return false;

        Punto rel = {
            diff.x - offset[u].x + offset[v].x,
            diff.y - offset[u].y + offset[v].y
        };

        if (conocido[rv] && !conocido[ru]) {
            valorRaiz[ru] = {valorRaiz[rv].x + rel.x, valorRaiz[rv].y + rel.y};
            conocido[ru] = true;
        } else if (conocido[ru] && !conocido[rv]) {
            valorRaiz[rv] = {valorRaiz[ru].x - rel.x, valorRaiz[ru].y - rel.y};
            conocido[rv] = true;
        }

        padre[ru] = rv;
        offset[ru] = rel;
        return true;
    }
};

int main(int argc, char* argv[]) {
    std::string ruta = (argc > 1) ? argv[1] : "input.txt";
    std::ifstream archivo(ruta);
    if (!archivo.is_open()) {
        std::cerr << "No se pudo abrir " << ruta << "\n";
        return 1;
    }

    Conjuntos dsu;
    std::vector<ReglaMedio> medios;
    std::string linea;

    while (std::getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') linea.pop_back();
        if (linea.empty()) continue;
        if (linea.back() == '.') linea.pop_back();

        std::stringstream ss(linea);
        std::vector<std::string> pal;
        std::string s;
        while (ss >> s) pal.push_back(s);
        if (pal.size() < 4) continue;

        size_t idx = (pal[0] == "El" || pal[0] == "La") ? 1 : 0;
        std::string dest = pal[idx];
        bool hecho = false;

        // Regla de punto medio: Z is between X and Y
        for (size_t i = idx + 1; i + 3 < pal.size(); i++) {
            if (pal[i] == "entre" || pal[i] == "between") {
                medios.push_back({dest, pal[i + 1], pal[i + 3]});
                hecho = true;
                break;
            }
        }
        if (hecho) continue;

        // Coordenada directa: X is at 10,20
        for (size_t i = idx + 1; i + 1 < pal.size(); i++) {
            if (pal[i] == "en" || pal[i] == "at") {
                size_t coma = pal[i + 1].find(',');
                if (coma != std::string::npos) {
                    long long x = std::stoll(pal[i + 1].substr(0, coma));
                    long long y = std::stoll(pal[i + 1].substr(coma + 1));
                    dsu.fijarCoord(dest, {x, y});
                    hecho = true;
                    break;
                }
            }
        }
        if (hecho) continue;

        // Posicion relativa: Y is dx,dy from X
        for (size_t i = idx + 1; i < pal.size(); i++) {
            size_t coma = pal[i].find(',');
            if (coma != std::string::npos) {
                long long dx = std::stoll(pal[i].substr(0, coma));
                long long dy = (coma + 1 < pal[i].size()) ? std::stoll(pal[i].substr(coma + 1))
                                                          : std::stoll(pal[i + 1]);
                std::string orig = pal.back();
                if (orig == "noroeste") orig = "NW";
                if (orig == "gravedad") orig = "CG";
                dsu.unir(dest, orig, {dx, dy});
                break;
            }
        }
    }

    // Vamos deduciendo nuevas relaciones hasta que no cambie nada
    bool cambios = true;
    while (cambios) {
        cambios = false;

        std::map<std::pair<std::string, std::string>, std::pair<std::string, Punto>> pares;
        std::map<std::pair<std::string, std::string>, std::pair<std::string, Punto>> centroExt;

        for (size_t i = 0; i < medios.size(); i++) {
            const ReglaMedio& m = medios[i];
            std::string rc = dsu.buscar(m.centro);
            std::string ra = dsu.buscar(m.a);
            std::string rb = dsu.buscar(m.b);

            Punto sumaOff = {
                dsu.offset[m.a].x + dsu.offset[m.b].x,
                dsu.offset[m.a].y + dsu.offset[m.b].y
            };
            auto clave = (ra < rb) ? std::make_pair(ra, rb) : std::make_pair(rb, ra);

            if (pares.count(clave)) {
                std::string cPrev = pares[clave].first;
                Punto offPrev = pares[clave].second;
                Punto diff = {(sumaOff.x - offPrev.x) / 2, (sumaOff.y - offPrev.y) / 2};
                if (dsu.unir(m.centro, cPrev, diff)) cambios = true;
            } else {
                pares[clave] = {m.centro, sumaOff};
            }

            auto ce1 = std::make_pair(rc, ra);
            Punto off1 = {
                2 * dsu.offset[m.centro].x - dsu.offset[m.a].x,
                2 * dsu.offset[m.centro].y - dsu.offset[m.a].y
            };
            if (centroExt.count(ce1)) {
                std::string bPrev = centroExt[ce1].first;
                Punto offPrev = centroExt[ce1].second;
                if (dsu.unir(m.b, bPrev, {off1.x - offPrev.x, off1.y - offPrev.y})) cambios = true;
            } else {
                centroExt[ce1] = {m.b, off1};
            }

            auto ce2 = std::make_pair(rc, rb);
            Punto off2 = {
                2 * dsu.offset[m.centro].x - dsu.offset[m.b].x,
                2 * dsu.offset[m.centro].y - dsu.offset[m.b].y
            };
            if (centroExt.count(ce2)) {
                std::string aPrev = centroExt[ce2].first;
                Punto offPrev = centroExt[ce2].second;
                if (dsu.unir(m.a, aPrev, {off2.x - offPrev.x, off2.y - offPrev.y})) cambios = true;
            } else {
                centroExt[ce2] = {m.a, off2};
            }
        }

        for (size_t i = 0; i < medios.size(); i++) {
            const ReglaMedio& m = medios[i];
            bool kc = dsu.tieneCoord(m.centro);
            bool ka = dsu.tieneCoord(m.a);
            bool kb = dsu.tieneCoord(m.b);

            if (ka && kb && !kc) {
                Punto pa = dsu.obtenerCoord(m.a);
                Punto pb = dsu.obtenerCoord(m.b);
                if (dsu.fijarCoord(m.centro, {(pa.x + pb.x) / 2, (pa.y + pb.y) / 2})) cambios = true;
            } else if (kc && ka && !kb) {
                Punto pc = dsu.obtenerCoord(m.centro);
                Punto pa = dsu.obtenerCoord(m.a);
                if (dsu.fijarCoord(m.b, {2 * pc.x - pa.x, 2 * pc.y - pa.y})) cambios = true;
            } else if (kc && kb && !ka) {
                Punto pc = dsu.obtenerCoord(m.centro);
                Punto pb = dsu.obtenerCoord(m.b);
                if (dsu.fijarCoord(m.a, {2 * pc.x - pb.x, 2 * pc.y - pb.y})) cambios = true;
            }
        }
    }

    if (dsu.tieneCoord("SHOVEL")) {
        Punto r1 = dsu.obtenerCoord("SHOVEL");
        std::cout << "Parte 1 (SHOVEL): " << r1.x << "," << r1.y << "\n";
    }
    if (dsu.tieneCoord("X")) {
        Punto r2 = dsu.obtenerCoord("X");
        std::cout << "Parte 2 (X): " << r2.x << "," << r2.y << "\n";
    }

    return 0;
}