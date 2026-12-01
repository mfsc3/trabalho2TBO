#include <iostream>
#include <string>
#include <vector>
#include "datamining.h"
#include "ordenacao.h"

using namespace std;

bool ehDigito(char c) {
    return c >= '0' && c <= '9';
}

bool ehLetra(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

bool ehDDD(const string& s) {
    return s.size() == 4 && s[0] == '(' && ehDigito(s[1]) && ehDigito(s[2]) && s[3] == ')';
}

bool ehPontuacaoBorda(char c) {
    return c == '.' || c == ',' || c == ';' || c == ':' ||
           c == '!' || c == '?' || c == '"' || c == '\'' ||
           c == '[' || c == ']' || c == '<' || c == '>';
}

string limparPontas(const string& s) {
    int ini = 0;
    int fim = (int)s.size() - 1;

    while (ini <= fim) {
        char c = s[ini];
        if (ehPontuacaoBorda(c)) {
            ini++;
        } else if (c == '(') {
            bool comecaComDDD = (ini + 3 <= fim) && ehDigito(s[ini + 1]) &&
                                ehDigito(s[ini + 2]) && s[ini + 3] == ')';
            if (!comecaComDDD) ini++;
            else break;
        } else {
            break;
        }
    }

    while (fim >= ini) {
        char c = s[fim];
        if (ehPontuacaoBorda(c)) {
            fim--;
        } else if (c == ')') {
            bool ehApenasDDD = (fim - ini + 1 == 4) && s[ini] == '(' &&
                               ehDigito(s[ini + 1]) && ehDigito(s[ini + 2]);
            if (!ehApenasDDD) fim--;
            else break;
        } else {
            break;
        }
    }

    if (ini > fim) return "";
    return s.substr(ini, fim - ini + 1);
}

void minerarDados(istream& texto, vector<string>& emails, vector<string>& datas, vector<string>& telefones) {
    texto.clear();
    texto.seekg(0, ios::beg);

    string bruto;
    string pendente = "";
    bool temPendente = false;

    while (temPendente || (texto >> bruto)) {
        if (temPendente) {
            bruto = pendente;
            temPendente = false;
        }

        string palavra = limparPontas(bruto);
        if (palavra.empty()) continue;

        if (ehDDD(palavra)) {
            string proxBruto;
            if (texto >> proxBruto) {
                string proxLimpa = limparPontas(proxBruto);
                string candidato = palavra + " " + proxLimpa;
                if (ehTelefone(candidato)) {
                    telefones.push_back(candidato);
                    continue;
                } else {
                    pendente = proxBruto;
                    temPendente = true;
                    continue;
                }
            }
        }

        if (ehEmail(palavra)) {
            emails.push_back(palavra);
        } else if (ehData(palavra)) {
            datas.push_back(palavra);
        } else if (ehTelefone(palavra)) {
            telefones.push_back(palavra);
        }
    }
}

bool ehEmail(const string& s) {
    int n = (int)s.size();
    int posArroba = -1;

    for (int i = 0; i < n; i++) {
        if (s[i] == '@') {
            if (posArroba != -1) return false; // Mais de um '@'
            posArroba = i;
        }
    }
    if (posArroba <= 0 || posArroba >= n - 1) return false;

    if (s[0] == '.' || s[posArroba - 1] == '.') return false;
    for (int i = 0; i < posArroba; i++) {
        char c = s[i];
        bool valido = ehLetra(c) || ehDigito(c) || c == '.' || c == '_' || c == '-';
        if (!valido) return false;
        if (c == '.' && i + 1 < posArroba && s[i + 1] == '.') return false;
    }

    int iniDom = posArroba + 1;
    if (s[iniDom] == '.' || s[iniDom] == '-' || s[n - 1] == '.' || s[n - 1] == '-') {
        return false;
    }

    int ultimoPonto = -1;
    for (int i = iniDom; i < n; i++) {
        char c = s[i];
        bool valido = ehLetra(c) || ehDigito(c) || c == '.' || c == '-';
        if (!valido) return false;
        if (c == '.') {
            if (i + 1 < n && (s[i + 1] == '.' || s[i + 1] == '-')) return false;
            ultimoPonto = i;
        }
        if (c == '-' && i + 1 < n && s[i + 1] == '.') return false;
    }

    if (ultimoPonto == -1) return false;
    int tamExtensao = n - 1 - ultimoPonto;
    if (tamExtensao < 2) return false;

    for (int i = ultimoPonto + 1; i < n; i++) {
        if (!ehLetra(s[i])) return false;
    }

    return true;
}

bool ehData(const string& s) {
    if (s.size() != 10) return false;

    char sep = s[2];
    if ((sep != '/' && sep != '-') || s[5] != sep) return false;

    int posDigitos[8] = {0, 1, 3, 4, 6, 7, 8, 9};
    for (int i = 0; i < 8; i++) {
        if (!ehDigito(s[posDigitos[i]])) return false;
    }

    int dia = (s[0] - '0') * 10 + (s[1] - '0');
    int mes = (s[3] - '0') * 10 + (s[4] - '0');
    int ano = (s[6] - '0') * 1000 + (s[7] - '0') * 100 +
              (s[8] - '0') * 10 + (s[9] - '0');

    if (mes < 1 || mes > 12 || ano < 1) return false;

    int diasNoMes[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool bissexto = (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
    if (bissexto) diasNoMes[2] = 29;

    return dia >= 1 && dia <= diasNoMes[mes];
}

bool ehTelefone(const string& s) {
    int n = (int)s.size();
    int i = 0;
    bool temDDD = false;

    if (n >= 4 && s[0] == '(' && ehDigito(s[1]) && ehDigito(s[2]) && s[3] == ')') {
        temDDD = true;
        i = 4;
        if (i < n && s[i] == ' ') i++;
    }

    int posHifen = -1;
    int digitosAntes = 0;
    int digitosDepois = 0;
    char primeiroDigito = '\0';

    for (int k = i; k < n; k++) {
        if (ehDigito(s[k])) {
            if (digitosAntes == 0 && digitosDepois == 0) {
                primeiroDigito = s[k];
            }
            if (posHifen == -1) digitosAntes++;
            else digitosDepois++;
        } else if (s[k] == '-' && posHifen == -1) {
            posHifen = k;
        } else {
            return false;
        }
    }

    if (posHifen != -1) {
        bool fixo = (digitosAntes == 4 && digitosDepois == 4);
        bool celular = (digitosAntes == 5 && digitosDepois == 4 && primeiroDigito == '9');
        return fixo || celular;
    }

    if (temDDD) {
        bool fixo = (digitosAntes == 8);
        bool celular = (digitosAntes == 9 && primeiroDigito == '9');
        return fixo || celular;
    }

    return false;
}
