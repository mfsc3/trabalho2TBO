#include <iostream>
#include <sstream>
#include <vector>
#include <fstream>
#include <string>
#include "kmp.h"

using namespace std;

vector<int> failure_function(const string &padrao);

vector<int> kmp(istream &texto,const string &padrao);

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

void buscaKMP(const string &texto){
    cout << "Digite a palavra a buscar: ";
    string padrao;
    if(!getline(cin, padrao) || padrao.empty())
        return;

    istringstream fluxo(texto);
    vector<int> resultado = kmp(fluxo, padrao);

    cout << "Quantidade de ocorrências da palavra \"" << padrao << "\": " << resultado.size() << "\n";

    if(!resultado.empty()){
        cout << "Índices: ";
        for(size_t i = 0; i < resultado.size(); i++){
            if(i > 0) cout << ", ";
            cout << resultado[i];
        }
        cout << "\n";
    }
}