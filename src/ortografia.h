#pragma once

#include <string>
#include <vector>

#include "texto.h"

using namespace std;

using ErroOrtografico = PalavraTexto;

bool carregarDicionario(const string &caminho, vector<string> &dicionario);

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

void verificarOrtografia(const string &texto, const vector<string> &dicionario);

void verificarOrtografiaDigitada(const vector<string> &dicionario);
