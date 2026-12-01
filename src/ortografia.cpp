#include "ortografia.h"

#include <cstdlib>
#include <iostream>

#include "busca.h"
#include "ordenacao.h"

using namespace std;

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

vector<ErroOrtografico> verificarOrtografia(
    const string &texto,
    const vector<string> &dicionario
) {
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

    return erros;
}

vector<ErroOrtografico> verificarOrtografiaDigitada(const vector<string> &dicionario) {
    string textoDigitado = lerTextoUsuario();
    if (textoDigitado.empty()) {
        cout << "Nenhum texto informado.\n";
        return {};
    }
    return verificarOrtografia(textoDigitado, dicionario);
}

namespace {

const vector<string> alfabetoPortugues = {
    "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m",
    "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z",
    "à", "á", "â", "ã", "ç", "é", "ê", "í", "ó", "ô", "õ", "ú", "ü"
};

int contarBordasComuns(const vector<string> &a, const vector<string> &b) {
    size_t limite = a.size();
    if (b.size() < limite) limite = b.size();

    size_t prefixo = 0;
    while (prefixo < limite && a[prefixo] == b[prefixo]) {
        prefixo++;
    }

    size_t sufixo = 0;
    while (prefixo + sufixo < limite &&
           a[a.size() - 1 - sufixo] == b[b.size() - 1 - sufixo]) {
        sufixo++;
    }

    return static_cast<int>(prefixo + sufixo);
}

bool sugestaoMelhor(
    const vector<string> &letrasErrada,
    const string &a,
    const string &b
) {
    vector<string> letrasA = separarLetras(a);
    vector<string> letrasB = separarLetras(b);

    int bordasA = contarBordasComuns(letrasErrada, letrasA);
    int bordasB = contarBordasComuns(letrasErrada, letrasB);
    if (bordasA != bordasB) return bordasA > bordasB;

    int diffA = abs(static_cast<int>(letrasErrada.size()) - static_cast<int>(letrasA.size()));
    int diffB = abs(static_cast<int>(letrasErrada.size()) - static_cast<int>(letrasB.size()));
    if (diffA != diffB) return diffA < diffB;

    return a < b;
}

void testarCandidato(
    const string &candidato,
    const vector<string> &dicionario,
    vector<string> &validos
) {
    if (busca_binaria(dicionario, candidato)) {
        validos.push_back(candidato);
    }
}

void buscarEdicoesNoDicionario(
    const string &palavra,
    const vector<string> &dicionario,
    vector<string> &validos
) {
    vector<string> letras = separarLetras(palavra);
    size_t n = letras.size();

    for (size_t i = 0; i < n; i++) {
        string candidato;
        for (size_t j = 0; j < n; j++) {
            if (j != i) candidato += letras[j];
        }
        if (!candidato.empty()) {
            testarCandidato(candidato, dicionario, validos);
        }
    }

    for (size_t i = 0; i + 1 < n; i++) {
        if (letras[i] == letras[i + 1]) continue;
        swap(letras[i], letras[i + 1]);
        testarCandidato(juntarLetras(letras), dicionario, validos);
        swap(letras[i], letras[i + 1]);
    }

    for (size_t i = 0; i < n; i++) {
        string original = letras[i];
        for (const string &novaLetra : alfabetoPortugues) {
            if (novaLetra == original) continue;
            letras[i] = novaLetra;
            testarCandidato(juntarLetras(letras), dicionario, validos);
        }
        letras[i] = original;
    }

    for (size_t i = 0; i <= n; i++) {
        string prefixo;
        for (size_t j = 0; j < i; j++) prefixo += letras[j];
        string sufixo;
        for (size_t j = i; j < n; j++) sufixo += letras[j];

        for (const string &novaLetra : alfabetoPortugues) {
            testarCandidato(prefixo + novaLetra + sufixo, dicionario, validos);
        }
    }
}

}

vector<string> gerarEdicoesDistancia1(const string &palavra) {
    vector<string> letras = separarLetras(palavra);
    size_t n = letras.size();
    vector<string> candidatos;
    candidatos.reserve((2 * alfabetoPortugues.size() + 2) * n + alfabetoPortugues.size());

    for (size_t i = 0; i < n; i++) {
        string candidato;
        for (size_t j = 0; j < n; j++) {
            if (j != i) candidato += letras[j];
        }
        if (!candidato.empty()) {
            candidatos.push_back(candidato);
        }
    }

    for (size_t i = 0; i + 1 < n; i++) {
        if (letras[i] == letras[i + 1]) continue;
        swap(letras[i], letras[i + 1]);
        candidatos.push_back(juntarLetras(letras));
        swap(letras[i], letras[i + 1]);
    }

    for (size_t i = 0; i < n; i++) {
        string original = letras[i];
        for (const string &novaLetra : alfabetoPortugues) {
            if (novaLetra == original) continue;
            letras[i] = novaLetra;
            candidatos.push_back(juntarLetras(letras));
        }
        letras[i] = original;
    }

    for (size_t i = 0; i <= n; i++) {
        string prefixo;
        for (size_t j = 0; j < i; j++) prefixo += letras[j];
        string sufixo;
        for (size_t j = i; j < n; j++) sufixo += letras[j];

        for (const string &novaLetra : alfabetoPortugues) {
            candidatos.push_back(prefixo + novaLetra + sufixo);
        }
    }

    return candidatos;
}

vector<SugestaoCorrecao> sugerirCorrecoes(
    const string &palavraErrada,
    const vector<string> &dicionario,
    int maxSugestoes
) {
    vector<SugestaoCorrecao> sugestoes;
    if (maxSugestoes <= 0 || dicionario.empty()) {
        return sugestoes;
    }

    string normalizada = normalizarMinusculas(palavraErrada);
    vector<string> letrasErrada = separarLetras(normalizada);

    vector<string> edicoes1 = gerarEdicoesDistancia1(normalizada);
    vector<string> validos;
    int distanciaEncontrada = 1;

    for (const string &candidato : edicoes1) {
        if (busca_binaria(dicionario, candidato)) {
            validos.push_back(candidato);
        }
    }

    if (validos.empty()) {
        distanciaEncontrada = 2;
        ordenarEDeduplicar(edicoes1);
        for (const string &ed1 : edicoes1) {
            buscarEdicoesNoDicionario(ed1, dicionario, validos);
        }
    }

    ordenarEDeduplicar(validos);

    insertionSort(validos, [&](const string &a, const string &b) {
        return sugestaoMelhor(letrasErrada, a, b);
    });

    size_t total = validos.size();
    if (static_cast<size_t>(maxSugestoes) < total) {
        total = static_cast<size_t>(maxSugestoes);
    }

    sugestoes.reserve(total);
    for (size_t i = 0; i < total; i++) {
        sugestoes.push_back({validos[i], distanciaEncontrada});
    }

    return sugestoes;
}

void mostrarSugestoesCorrecao(
    const vector<ErroOrtografico> &erros,
    const vector<string> &dicionario
) {
    cout << "\n=== Sugestões de correção ===\n";

    vector<string> palavrasConsultadas;
    vector<vector<SugestaoCorrecao>> cacheSugestoes;

    for (const ErroOrtografico &erro : erros) {
        int indiceCache = -1;
        for (size_t i = 0; i < palavrasConsultadas.size(); i++) {
            if (palavrasConsultadas[i] == erro.normalizada) {
                indiceCache = static_cast<int>(i);
                break;
            }
        }

        if (indiceCache == -1) {
            palavrasConsultadas.push_back(erro.normalizada);
            cacheSugestoes.push_back(sugerirCorrecoes(erro.normalizada, dicionario));
            indiceCache = static_cast<int>(cacheSugestoes.size()) - 1;
        }

        const vector<SugestaoCorrecao> &sugestoes = cacheSugestoes[indiceCache];

        cout << "  - \"" << erro.palavra << "\" (linha " << erro.linha
             << ", índice " << erro.inicio << ") -> ";

        if (sugestoes.empty()) {
            cout << "nenhuma sugestão próxima\n";
        } else {
            for (size_t i = 0; i < sugestoes.size(); i++) {
                if (i > 0) cout << ", ";
                cout << sugestoes[i].palavra << " (dist " << sugestoes[i].distancia << ")";
            }
            cout << "\n";
        }
    }
}
