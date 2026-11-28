#include <vector>
#include <string>
#include "busca.h"

using namespace std;

bool busca_binaria(const vector<string> &dic, const string &p){
    int ini = 0, fim = (int)dic.size() - 1;
    while(ini <= fim){
        int meio = ini + (fim - ini) / 2;
        if(dic[meio] == p) return true;
        if(dic[meio] < p) ini = meio + 1;
        else fim = meio - 1;
    }
    return false;
}
