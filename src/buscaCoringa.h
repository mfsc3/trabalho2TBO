#pragma once

#include <vector>
#include <string>
#include <istream>


using namespace std;

vector<int> buscarComCoringa(istream &texto, const string& padrao);

vector<string> dividirPadrao(const string& padrao, char delimitador, vector<int>& offsets);