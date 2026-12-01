#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "buscaCoringa.h"
#include "kmp.h"

using namespace std;

vector<string> dividirPadrao(const string& padrao, char delimitador, vector<int>& offsets) {
    vector<string> pedacos;
    int m = (int) padrao.size();
    int i = 0;
    int inicio = i;

    while (i < m) {
        if (padrao[i] == delimitador) {
            i++;
        } else {
            inicio = i;
            while (i < m && padrao[i] != delimitador) {
                i++;
            }
            pedacos.push_back(padrao.substr(inicio, i - inicio));
            offsets.push_back(inicio);
        }
    }

    return pedacos;
}

vector<int> buscarComCoringa(istream& texto, const string& padrao) {
    vector<int> resultados;
    int m = (int)padrao.size();
    if (m == 0) return resultados;

    texto.clear();
    texto.seekg(0, ios::end);
    int n = (int)texto.tellg();
    texto.seekg(0, ios::beg);

    if (m > n) return resultados;

    vector<int> offsets;
    vector<string> subpadroes = dividirPadrao(padrao, '*', offsets);

    if (subpadroes.empty()) {
        for (int pos = 0; pos <= n - m; pos++) {
            resultados.push_back(pos);
        }
        return resultados;
    }

    vector<vector<int>> indices_ocorrencias_subpadroes;
    for (size_t i = 0; i < subpadroes.size(); i++) {
        texto.clear();
        texto.seekg(0, ios::beg);
        indices_ocorrencias_subpadroes.push_back(kmp(texto, subpadroes[i]));
    }

    vector<size_t> cursor(subpadroes.size(), 0);
    int inicioReal;
    bool casou;

    for(int posAncora : indices_ocorrencias_subpadroes[0]) {
        inicioReal = posAncora - offsets[0];

        if (inicioReal < 0 || inicioReal + m > n) continue;

        casou = true;
        for (size_t k = 1; k < subpadroes.size(); k++) {
            int posEsperada = inicioReal + offsets[k];
            const vector<int>& lista = indices_ocorrencias_subpadroes[k];

            while (cursor[k] < lista.size() && lista[cursor[k]] < posEsperada) {
                cursor[k]++;
            }

            if (cursor[k] >= lista.size() || lista[cursor[k]] != posEsperada) {
                casou = false;
                break;
            }
        }

        if (casou) {
            resultados.push_back(inicioReal);
        }
    }

    return resultados;
}