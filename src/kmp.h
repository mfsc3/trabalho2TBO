#pragma once

#include <vector>
#include <string>
#include <istream>


using namespace std;

vector<int> failure_function(const string &padrao);

vector<int> kmp(istream &texto, const string &padrao);

void buscaKMP(const string &texto);

vector<int> buscarComCoringa(istream &texto, const string& padrao);

vector<string> dividirPadrao(const string& padrao, char delimitador, vector<int>& offsets);
