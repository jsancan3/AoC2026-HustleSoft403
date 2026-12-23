#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#include "TablaHash.h"

using namespace std;

bool partirCoords(const string& texto, long long& x, long long& y) {
    size_t coma = texto.find(',');
    if (coma == string::npos) return false;
    x = stoll(texto.substr(0, coma));
    y = stoll(texto.substr(coma + 1));
    return true;
}

bool cargarReglas(const string& ruta, TablaHash& tabla) {
    ifstream archivo(ruta);
    if (!archivo.is_open()) {
        return false;
    }

    string linea;
    while (getline(archivo, linea)) {
        while (!linea.empty() && (linea.back() == '\r' || linea.back() == ' ' || linea.back() == '.')) {
            linea.pop_back();
        }
        if (linea.empty()) continue;

        istringstream ss(linea);
        string nombre, verbo, tercera;
        if (!(ss >> nombre >> verbo >> tercera)) continue;

        Regla r;
        r.nombre = nombre;

        if (tercera == "at") {
            string coords;
            if (!(ss >> coords) || !partirCoords(coords, r.x, r.y)) continue;
            r.tipo = FIJO;
            r.resuelto = true;
            tabla.insertar(r);
        } else if (tercera == "between") {
            string p1, conj, p2;
            if (!(ss >> p1 >> conj >> p2)) continue;
            r.tipo = PUNTO_MEDIO;
            r.ref1 = p1;
            r.ref2 = p2;
            tabla.insertar(r);
        } else {
            string palabraFrom, base;
            if (!(ss >> palabraFrom >> base)) continue;
            if (!partirCoords(tercera, r.dx, r.dy)) continue;
            r.tipo = DESPLAZADO;
            r.ref1 = base;
            tabla.insertar(r);
        }
    }

    archivo.close();
    return true;
}

// Recursion con memoizacion guardada en la propia tabla hash
bool calcularCoords(const string& nombre, TablaHash& tabla, long long& outX, long long& outY) {
    Regla* r = tabla.buscar(nombre);
    if (r == nullptr) return false;

    if (r->resuelto) {
        outX = r->x;
        outY = r->y;
        return true;
    }

    if (r->enCurso) return false;
    r->enCurso = true;

    if (r->tipo == DESPLAZADO) {
        long long bx = 0, by = 0;
        if (!calcularCoords(r->ref1, tabla, bx, by)) {
            r->enCurso = false;
            return false;
        }
        r->x = bx + r->dx;
        r->y = by + r->dy;
    } else if (r->tipo == PUNTO_MEDIO) {
        long long ax = 0, ay = 0, bx = 0, by = 0;
        if (!calcularCoords(r->ref1, tabla, ax, ay) || !calcularCoords(r->ref2, tabla, bx, by)) {
            r->enCurso = false;
            return false;
        }
        r->x = (ax + bx) / 2;
        r->y = (ay + by) / 2;
    }

    r->enCurso = false;
    r->resuelto = true;
    outX = r->x;
    outY = r->y;
    return true;
}

int main(int argc, char* argv[]) {
    string ruta = (argc > 1) ? argv[1] : "input.txt";
    TablaHash tabla;

    if (!cargarReglas(ruta, tabla)) {
        cerr << "Error abriendo " << ruta << endl;
        return 1;
    }

    long long x = 0, y = 0;
    if (!calcularCoords("SHOVEL", tabla, x, y)) {
        cerr << "No se pudieron calcular las coordenadas de SHOVEL" << endl;
        return 1;
    }

    cout << "Parte 1 (SHOVEL): " << x << "," << y << endl;
    return 0;
}
