#pragma once

#include <vector>
#include <string>
#include <istream>


using namespace std;

vector<string> dividirPadrao(const string& padrao, char delimitador, vector<int>& offsets);

vector<int> buscarComCoringa(istream &texto, const string& padrao);