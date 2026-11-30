#include "texto.h"

#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

namespace {

bool ehLetraAscii(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

// Letras latinas acentuadas em UTF-8 (bloco Latin-1 Supplement: U+00C0..U+00FF,
// exceto os símbolos de multiplicação 0x97 e divisão 0xB7).
bool ehLetraUtf8Latina(unsigned char b1, unsigned char b2) {
    if (b1 != 0xC3) return false;
    return (b2 >= 0x80 && b2 <= 0x96) ||
           (b2 >= 0x98 && b2 <= 0xB6) ||
           (b2 >= 0xB8 && b2 <= 0xBF);
}

// Retorna o tamanho em bytes (1 ou 2) se houver uma letra em texto[pos], ou 0 caso contrário.
size_t tamanhoLetra(const string &texto, size_t pos) {
    unsigned char b1 = static_cast<unsigned char>(texto[pos]);
    if (ehLetraAscii(b1)) {
        return 1;
    }
    if (pos + 1 < texto.size()) {
        unsigned char b2 = static_cast<unsigned char>(texto[pos + 1]);
        if (ehLetraUtf8Latina(b1, b2)) {
            return 2;
        }
    }
    return 0;
}

} // namespace

bool lerArquivo(const string &caminho, string &conteudo) {
    ifstream arq(caminho);
    if (!arq) return false;
    stringstream buffer;
    buffer << arq.rdbuf();
    conteudo = buffer.str();
    return true;
}

string lerTextoUsuario() {
    cout << "Digite ou cole o texto (pressione Enter em uma linha vazia para finalizar):\n";
    string textoCompleto;
    string linha;
    while (getline(cin, linha)) {
        if (linha.empty()) break;
        if (!textoCompleto.empty()) textoCompleto.push_back('\n');
        textoCompleto += linha;
    }
    return textoCompleto;
}

string resolverCaminho(const string &padraoSrc, const string &padraoRaiz) {
    ifstream teste(padraoSrc);
    if (teste.good()) return padraoSrc;
    return padraoRaiz;
}

string normalizarMinusculas(const string &palavra) {
    string resultado;
    resultado.reserve(palavra.size());

    for (size_t i = 0; i < palavra.size(); ) {
        unsigned char b1 = static_cast<unsigned char>(palavra[i]);
        if (b1 >= 'A' && b1 <= 'Z') {
            resultado.push_back(static_cast<char>(b1 + ('a' - 'A')));
            i++;
        } else if (b1 == 0xC3 && i + 1 < palavra.size()) {
            unsigned char b2 = static_cast<unsigned char>(palavra[i + 1]);
            // Converte maiúsculas acentuadas (À..Ö e Ø..Þ) para minúsculas somando 0x20.
            if ((b2 >= 0x80 && b2 <= 0x96) || (b2 >= 0x98 && b2 <= 0x9E)) {
                b2 = static_cast<unsigned char>(b2 + 0x20);
            }
            resultado.push_back(static_cast<char>(b1));
            resultado.push_back(static_cast<char>(b2));
            i += 2;
        } else {
            resultado.push_back(palavra[i]);
            i++;
        }
    }

    return resultado;
}

vector<PalavraTexto> extrairPalavras(const string &texto) {
    vector<PalavraTexto> palavras;
    int linhaAtual = 1;
    size_t i = 0;

    while (i < texto.size()) {
        size_t passo = tamanhoLetra(texto, i);
        if (passo == 0) {
            if (texto[i] == '\n') linhaAtual++;
            i++;
            continue;
        }

        size_t inicio = i;
        while (i < texto.size()) {
            size_t tam = tamanhoLetra(texto, i);
            if (tam == 0) break;
            i += tam;
        }

        string palavra = texto.substr(inicio, i - inicio);
        string normalizada = normalizarMinusculas(palavra);
        palavras.push_back({palavra, normalizada, inicio, i - inicio, linhaAtual});
    }

    return palavras;
}
