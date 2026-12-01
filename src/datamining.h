#pragma once

#include <string>
#include <vector>

using namespace std;

bool ehDigito(char c);
bool ehLetra(char c);
bool ehDDD(const string& s);
bool ehPontuacaoBorda(char c);
string limparPontas(const string& s);

bool ehEmail(const string& s);
bool ehData(const string& s);
bool ehTelefone(const string& s);

void minerarDados(istream& texto, vector<std::string>& emails, vector<std::string>& datas, vector<string>& telefones);
