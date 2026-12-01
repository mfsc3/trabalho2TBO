#include <vector>
#include <string>
#include <istream>
#include "ordenacao.h"

using namespace std;

void merge(const vector<string> &L, int e, int m, int d, vector<string> &L_dest) {
    int e_linha = e;
    int m_linha = m;

    for (int i = e; i < d; i++) {
        if (e_linha < m && (!(m_linha < d) || L[e_linha] <= L[m_linha])) {
            L_dest[i] = L[e_linha];
            e_linha++;
        } else {
            L_dest[i] = L[m_linha];
            m_linha++;
        }
    }
}

void merge_sort(vector<string> &L_aux, int e, int d, vector<string> &L) {
    if (e < d - 1) {
        int m = e + (d - e) / 2;
        merge_sort(L, e, m, L_aux);
        merge_sort(L, m, d, L_aux);
        merge(L_aux, e, m, d, L);
    }
}

void insertionSort(vector<string> &L, function<bool(const string &, const string &)> vemAntes) {
    int n = static_cast<int>(L.size());
    for (int i = 1; i < n; i++) {
        int j = i - 1;
        string valor = L[i];
        while (j >= 0 && vemAntes(valor, L[j])) {
            L[j + 1] = L[j];
            j--;
        }
        L[j + 1] = valor;
    }
}

bool menorOuIgualAlfabetico(const string& a, const string& b) {
    return a <= b;
}

bool menorOuIgualData(const string& a, const string& b) {
    string chaveA = a.substr(6, 4) + a.substr(3, 2) + a.substr(0, 2);
    string chaveB = b.substr(6, 4) + b.substr(3, 2) + b.substr(0, 2);
    return chaveA <= chaveB;
}

void intercalar(vector<string>& v, int ini, int meio, int fim, bool (*comp)(const string&, const string&)) {
    vector<string> aux;
    aux.reserve(fim - ini + 1);

    int i = ini, j = meio + 1;
    while (i <= meio && j <= fim) {
        if (comp(v[i], v[j])) aux.push_back(v[i++]);
        else aux.push_back(v[j++]);
    }
    while (i <= meio) aux.push_back(v[i++]);
    while (j <= fim) aux.push_back(v[j++]);

    for (size_t k = 0; k < aux.size(); k++) {
        v[ini + (int)k] = aux[k];
    }
}

void mergeSortRec(vector<string>& v, int ini, int fim, bool (*comp)(const string&, const string&)) {
    if (ini >= fim) return;
    int meio = ini + (fim - ini) / 2;
    mergeSortRec(v, ini, meio, comp);
    mergeSortRec(v, meio + 1, fim, comp);
    intercalar(v, ini, meio, fim, comp);
}

void ordenarERemoverDuplicatas(vector<string>& v, bool ordenarComoData = false) {
    if (v.empty()) return;

    mergeSortRec(v, 0, (int)v.size() - 1,
                 ordenarComoData ? menorOuIgualData : menorOuIgualAlfabetico);

    vector<string> unicos;
    unicos.push_back(v[0]);
    for (size_t i = 1; i < v.size(); i++) {
        if (v[i] != v[i - 1]) {
            unicos.push_back(v[i]);
        }
    }
    v = unicos;
}