#pragma once

#include <vector>
#include <string>
#include <istream>


using namespace std;

vector<int> failure_function(const string &padrao);

vector<int> kmp(istream &texto, const string &padrao);

void buscaKMP(const string &texto);

void buscaKMP(const std::string &texto);