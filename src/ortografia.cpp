#include "ortografia.h"

#include <fstream>
#include <iostream>

#include "busca.h"
#include "ordenacao.h"

using namespace std;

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

    if (dicionario.size() > 1) {
        vector<string> aux = dicionario;
        merge_sort(aux, 0, static_cast<int>(dicionario.size()), dicionario);

        size_t escrita = 1;
        for (size_t i = 1; i < dicionario.size(); i++) {
            if (dicionario[i] != dicionario[escrita - 1]) {
                dicionario[escrita++] = dicionario[i];
            }
        }
        dicionario.resize(escrita);
    }

    cout << "Dicionário carregado e ordenado: " << dicionario.size() << " palavras únicas\n";

    return true;
}

vector<ErroOrtografico> encontrarErrosOrtograficos(
    const string &texto,
    const vector<string> &dicionario
) {
    vector<ErroOrtografico> erros;
    vector<PalavraTexto> palavras = extrairPalavras(texto);

    for (const PalavraTexto &item : palavras) {
        if (!busca_binaria(dicionario, item.normalizada)) {
            erros.push_back(item);
        }
    }

    return erros;
}

string marcarErrosNoTexto(
    const string &texto,
    const vector<ErroOrtografico> &erros,
    const string &prefixo,
    const string &sufixo
) {
    if (erros.empty()) return texto;

    string marcado;
    marcado.reserve(texto.size() + erros.size() * (prefixo.size() + sufixo.size()));

    size_t pos = 0;
    for (const ErroOrtografico &erro : erros) {
        marcado.append(texto, pos, erro.inicio - pos);
        marcado.append(prefixo);
        marcado.append(texto, erro.inicio, erro.tamanho);
        marcado.append(sufixo);
        pos = erro.inicio + erro.tamanho;
    }

    marcado.append(texto, pos, texto.size() - pos);
    return marcado;
}

void verificarOrtografia(const string &texto, const vector<string> &dicionario) {
    vector<ErroOrtografico> erros = encontrarErrosOrtograficos(texto, dicionario);

    cout << "\n=== Erros ortográficos ===\n";
    cout << "Total encontrado: " << erros.size() << "\n";

    if (!erros.empty()) {
        cout << "\nPalavras não encontradas no dicionário:\n";
        for (const ErroOrtografico &erro : erros) {
            cout << "  - \"" << erro.palavra << "\" (linha " << erro.linha
                 << ", índice " << erro.inicio << ")\n";
        }

        cout << "\nTexto com erros marcados:\n"
             << marcarErrosNoTexto(texto, erros, "[", "]") << "\n";
    } else {
        cout << "Nenhum erro ortográfico encontrado.\n";
    }
}

void verificarOrtografiaDigitada(const vector<string> &dicionario) {
    string textoDigitado = lerTextoUsuario();
    if (textoDigitado.empty()) {
        cout << "Nenhum texto informado.\n";
        return;
    }
    verificarOrtografia(textoDigitado, dicionario);
}
