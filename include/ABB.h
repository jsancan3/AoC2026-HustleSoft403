#ifndef ABB_H
#define ABB_H

#include <vector>

struct Registre {
    long long id;
    int vegades;
};

struct NodoABB {
    long long id;
    int vegades;
    NodoABB* esq;
    NodoABB* dret;

    NodoABB(long long valor) : id(valor), vegades(1), esq(nullptr), dret(nullptr) {}
};

class ABB {
private:
    NodoABB* arrel;

    NodoABB* inserirRec(NodoABB* node, long long id) {
        if (node == nullptr) {
            return new NodoABB(id);
        }
        if (id < node->id) {
            node->esq = inserirRec(node->esq, id);
        } else if (id > node->id) {
            node->dret = inserirRec(node->dret, id);
        } else {
            node->vegades++;
        }
        return node;
    }

    void inordreRec(NodoABB* node, std::vector<Registre>& res) const {
        if (node == nullptr) return;
        inordreRec(node->esq, res);
        Registre r;
        r.id = node->id;
        r.vegades = node->vegades;
        res.push_back(r);
        inordreRec(node->dret, res);
    }

    void esborrarRec(NodoABB* node) {
        if (node == nullptr) return;
        esborrarRec(node->esq);
        esborrarRec(node->dret);
        delete node;
    }

public:
    ABB() : arrel(nullptr) {}

    ~ABB() {
        esborrarRec(arrel);
    }

    void inserir(long long id) {
        arrel = inserirRec(arrel, id);
    }

    void obtenirRegistres(std::vector<Registre>& res) const {
        res.clear();
        inordreRec(arrel, res);
    }
};

#endif
