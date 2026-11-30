#pragma once

#include <vector>
#include <string>
#include <istream>


using namespace std;

vector<int> failure_function(const std::string &padrao);
vector<int> kmp(std::istream &texto, const std::string &padrao);
void buscaKMP(const std::string &texto);