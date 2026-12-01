#pragma once

#include <string>
#include <vector>

#include "texto.h"

using namespace std;

using ErroOrtografico = PalavraTexto;

struct SugestaoCorrecao {
    string palavra;
    int distancia;
};

vector<ErroOrtografico> encontrarErrosOrtograficos(
    const string &texto,
    const vector<string> &dicionario
);

string marcarErrosNoTexto(
    const string &texto,
    const vector<ErroOrtografico> &erros,
    const string &prefixo = "[",
    const string &sufixo = "]"
);

vector<ErroOrtografico> verificarOrtografia(
    const string &texto,
    const vector<string> &dicionario
);

vector<ErroOrtografico> verificarOrtografiaDigitada(const vector<string> &dicionario);

vector<string> gerarEdicoesDistancia1(const string &palavra);

vector<SugestaoCorrecao> sugerirCorrecoes(
    const string &palavraErrada,
    const vector<string> &dicionario,
    int maxSugestoes = 5
);

void mostrarSugestoesCorrecao(
    const vector<ErroOrtografico> &erros,
    const vector<string> &dicionario
);
