#pragma once

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

struct PalavraTexto {
    string palavra;
    string normalizada;
    size_t inicio;
    size_t tamanho;
    int linha;
};

bool lerArquivo(const string &caminho, string &conteudo);

string lerTextoUsuario();

string resolverCaminho(const string &padraoSrc, const string &padraoRaiz);

string normalizarMinusculas(const string &palavra);

vector<PalavraTexto> extrairPalavras(const string &texto);
