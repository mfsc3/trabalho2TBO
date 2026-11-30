#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "kmp.h"

using namespace std;

vector<int> failure_function(const string &padrao);

vector<int> kmp(istream &texto,const string &padrao);

vector<int> buscarComCoringa(istream &texto, const string& padrao);

vector<string> dividirPadrao(const string& padrao, char delimitador, vector<int>& offsets);

int main(){

    //vector<char> texto = {'a', 'b', 'c', 'a', 'c', 'd', 'a', 'b', 'c', 'd', 'a', 'b', 'c', 'a', 'b', 'c', 'd', 'a', 'b', 'c', 'd', 'b', 'c', 'a'};

    ifstream texto("poema.txt");
    if (!texto) return 1;

    string padrao;

    cout << "Digite o que voce procura:" << endl;
    cin >> padrao;

    vector<int> resultado = buscarComCoringa(texto, padrao);

    for(int i = 0; i < resultado.size(); i++){
        cout << resultado[i] << "\n";
    }

    return 0;
}

/*
a b c d 

a b a b c d 
0 0 
i   j

a r a r a q u a r a 
0 0 1 2 3 0
0 1 2 3 4 5 6 7 8 9
      i   j

aux = 1
i = 3
j = 5
*/

vector<int> failure_function(const string &padrao){
    int i = 0, j = 0;

    vector<int> aux(padrao.size(), 0);

    aux[i] = 0;

    for(j = 1; j < padrao.size(); j++){
        if(padrao[j] == padrao[i]){
            aux[j] = ++i;
        }
        else{
            if(i != 0){
                i = aux[i - 1];
                j--;
            }
            else{
                aux[j] = 0; 
            }
        }
    }

    return aux;
}

vector<int> kmp(istream &texto, const string &padrao){
    int indice_padrao = 0;
    long long i = 0;
    char c;
    string padrao_aux = padrao;

    vector<int> vetor_falha = failure_function(padrao_aux);
    vector<int> indices_ocorrencia;

    while(texto.get(c)){

        while(indice_padrao > 0 && c != padrao_aux[indice_padrao]){
            indice_padrao = vetor_falha[indice_padrao - 1];
        }

        if(indice_padrao < padrao_aux.size() && c == padrao_aux[indice_padrao]){
            indice_padrao++;
        }
        
        if(indice_padrao == padrao.size()){
            indices_ocorrencia.push_back(i - padrao.size() + 1);
            indice_padrao = vetor_falha[--indice_padrao]; 
        }

        i++;
    }

    return indices_ocorrencia;
}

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