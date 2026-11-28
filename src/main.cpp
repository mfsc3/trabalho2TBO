#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

vector<int> failure_function(const string &padrao);

vector<int> kmp(istream &texto, const string &padrao);

int main(){

    //vector<char> texto = {'a', 'b', 'c', 'a', 'c', 'd', 'a', 'b', 'c', 'd', 'a', 'b', 'c', 'a', 'b', 'c', 'd', 'a', 'b', 'c', 'd', 'b', 'c', 'a'};

    ifstream texto("poema.txt");
    if (!texto) return 1;

    string padrao = "Maria";

    vector<int> resultado = kmp(texto, padrao);

    for(int i = 0; i < resultado.size(); i++){
        cout << resultado[i] << "\n";
    }

    return 0;
}

