#ifndef TABLA_HASH_H
#define TABLA_HASH_H

#include <string>
#include <vector>

enum TipoRegla {
    FIJO,
    DESPLAZADO,
    PUNTO_MEDIO
};

struct Regla {
    std::string nombre;
    TipoRegla tipo;
    long long x;
    long long y;
    long long dx;
    long long dy;
    std::string ref1;
    std::string ref2;
    bool resuelto;
    bool enCurso;

    Regla()
        : tipo(FIJO), x(0), y(0), dx(0), dy(0), resuelto(false), enCurso(false) {}
};

struct NodoHash {
    Regla dato;
    NodoHash* sig;

    NodoHash(const Regla& r, NodoHash* siguiente) : dato(r), sig(siguiente) {}
};

// Tabla Hash con encadenamiento separado y rehashing (sin unordered_map)
class TablaHash {
private:
    std::vector<NodoHash*> tabla;
    int capacidad;
    int numElems;

    bool esPrimo(int n) const {
        if (n < 2) return false;
        for (int i = 2; i * i <= n; i++) {
            if (n % i == 0) return false;
        }
        return true;
    }

    int siguientePrimo(int n) const {
        while (!esPrimo(n)) n++;
        return n;
    }

    int calcularHash(const std::string& clave, int cap) const {
        unsigned long long h = 0;
        for (size_t i = 0; i < clave.size(); i++) {
            h = (h * 31 + (unsigned char)clave[i]) % cap;
        }
        return (int)h;
    }

    void rehash() {
        int nuevaCap = siguientePrimo(capacidad * 2);
        std::vector<NodoHash*> nuevaTabla(nuevaCap, nullptr);

        for (int i = 0; i < capacidad; i++) {
            NodoHash* actual = tabla[i];
            while (actual != nullptr) {
                NodoHash* sig = actual->sig;
                int pos = calcularHash(actual->dato.nombre, nuevaCap);
                actual->sig = nuevaTabla[pos];
                nuevaTabla[pos] = actual;
                actual = sig;
            }
        }
        tabla.swap(nuevaTabla);
        capacidad = nuevaCap;
    }

public:
    TablaHash(int capInicial = 101) : capacidad(siguientePrimo(capInicial)), numElems(0) {
        tabla.assign(capacidad, nullptr);
    }

    ~TablaHash() {
        for (int i = 0; i < capacidad; i++) {
            NodoHash* actual = tabla[i];
            while (actual != nullptr) {
                NodoHash* borrar = actual;
                actual = actual->sig;
                delete borrar;
            }
        }
    }

    Regla* buscar(const std::string& clave) {
        int pos = calcularHash(clave, capacidad);
        NodoHash* actual = tabla[pos];
        while (actual != nullptr) {
            if (actual->dato.nombre == clave) {
                return &actual->dato;
            }
            actual = actual->sig;
        }
        return nullptr;
    }

    void insertar(const Regla& r) {
        Regla* existente = buscar(r.nombre);
        if (existente != nullptr) {
            *existente = r;
            return;
        }
        if (numElems + 1 > capacidad) {
            rehash();
        }
        int pos = calcularHash(r.nombre, capacidad);
        tabla[pos] = new NodoHash(r, tabla[pos]);
        numElems++;
    }

    int tamano() const {
        return numElems;
    }

    int getCapacidad() const {
        return capacidad;
    }
};

#endif
