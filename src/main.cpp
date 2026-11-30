#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "kmp.h"

using namespace std;

bool ler_arquivo(const string &caminho, string &conteudo);

int main()
{
    string texto;
    if (!ler_arquivo("../dados/poema.txt", texto))
    {
        cerr << "Erro ao abrir o arquivo de texto.\n";
        return 1;
    }

    while (true)
    {
        cout << "\nDigite a palavra a buscar (Enter vazio para sair): ";
        string padrao;
        if (!getline(cin, padrao) || padrao.empty())
            break;

        istringstream fluxo(texto);
        vector<int> resultado = kmp(fluxo, padrao);

        cout << "Quantidade de ocorrências da palavra " << padrao << ": " << resultado.size() << "\n";

        if (!resultado.empty())
        {
            cout << "Índices: ";
            for (size_t i = 0; i < resultado.size(); i++)
            {
                if (i > 0)
                    cout << ", ";
                cout << resultado[i];
            }
            cout << "\n";
        }
    }
    return 0;
}

bool ler_arquivo(const string &caminho, string &conteudo)
{
    ifstream arq(caminho);
    if (!arq)
        return false;
    stringstream buffer;
    buffer << arq.rdbuf();
    conteudo = buffer.str();
    return true;
}