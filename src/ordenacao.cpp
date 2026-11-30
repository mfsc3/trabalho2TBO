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

