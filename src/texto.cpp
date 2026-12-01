#include "texto.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

#include "ordenacao.h"

using namespace std;

namespace {

bool ehLetraAscii(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

bool ehLetraUtf8Latina(unsigned char b1, unsigned char b2) {
    if (b1 != 0xC3) return false;
    return (b2 >= 0x80 && b2 <= 0x96) ||
           (b2 >= 0x98 && b2 <= 0xB6) ||
           (b2 >= 0xB8 && b2 <= 0xBF);
}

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

}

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

vector<string> separarLetras(const string &palavra) {
    vector<string> letras;
    size_t i = 0;
    while (i < palavra.size()) {
        unsigned char b1 = static_cast<unsigned char>(palavra[i]);
        if (b1 < 0x80) {
            letras.push_back(palavra.substr(i, 1));
            i++;
        } else if ((b1 & 0xE0) == 0xC0 && i + 1 < palavra.size()) {
            letras.push_back(palavra.substr(i, 2));
            i += 2;
        } else if ((b1 & 0xF0) == 0xE0 && i + 2 < palavra.size()) {
            letras.push_back(palavra.substr(i, 3));
            i += 3;
        } else {
            letras.push_back(palavra.substr(i, 1));
            i++;
        }
    }
    return letras;
}

string juntarLetras(const vector<string> &letras) {
    string resultado;
    for (const string &letra : letras) {
        resultado += letra;
    }
    return resultado;
}

void ordenarEDeduplicar(vector<string> &lista) {
    if (lista.size() <= 1) return;

    vector<string> aux = lista;
    merge_sort(aux, 0, static_cast<int>(lista.size()), lista);

    size_t escrita = 1;
    for (size_t i = 1; i < lista.size(); i++) {
        if (lista[i] != lista[escrita - 1]) {
            lista[escrita++] = lista[i];
        }
    }
    lista.resize(escrita);
}

bool carregarDicionario(const string &caminho, vector<string> &dicionario) {
    ifstream arq(caminho);
    if (!arq) return false;

    dicionario.clear();
    string linha;
    while (getline(arq, linha)) {
        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }
        if (linha.empty()) continue;

        dicionario.push_back(normalizarMinusculas(linha));
    }

    ordenarEDeduplicar(dicionario);

    cout << "Dicionário carregado e ordenado: " << dicionario.size() << " palavras únicas\n";

    return true;
}


//só p/ usuario poder escolher o texto, feito 100% com IA
string escolherArquivoTexto(const string &pastaSrc, const string &pastaRaiz) {
    string pasta;
    if (filesystem::is_directory(pastaSrc)) {
        pasta = pastaSrc;
    } else if (filesystem::is_directory(pastaRaiz)) {
        pasta = pastaRaiz;
    } else {
        return "";
    }

    vector<string> nomes;
    for (const auto &entrada : filesystem::directory_iterator(pasta)) {
        if (!entrada.is_regular_file()) continue;
        if (entrada.path().extension() != ".txt") continue;

        string nome = entrada.path().filename().string();
        if (nome == "dicionario.txt") continue;

        nomes.push_back(nome);
    }

    if (nomes.empty()) return "";

    ordenarEDeduplicar(nomes);

    cout << "Arquivos disponíveis em " << pasta << ":\n";
    for (size_t i = 0; i < nomes.size(); i++) {
        cout << "  " << (i + 1) << " - " << nomes[i] << "\n";
    }

    int escolha = 0;
    while (escolha < 1 || escolha > static_cast<int>(nomes.size())) {
        cout << "Escolha o número do arquivo: ";
        if (!(cin >> escolha)) {
            cin.clear();
            cin.ignore(10000, '\n');
            escolha = 0;
            cout << "Opção inválida.\n";
            continue;
        }
        cin.ignore();
        if (escolha < 1 || escolha > static_cast<int>(nomes.size())) {
            cout << "Opção inválida.\n";
        }
    }

    return pasta + "/" + nomes[escolha - 1];
}
