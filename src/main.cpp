#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "kmp.h"
#include "ortografia.h"
#include "texto.h"
#include "buscaCoringa.h"
#include "datamining.h"
#include "ordenacao.h"

using namespace std;

void executarBuscaCoringa(const string &texto);
void executarMineracao(const string &texto);
void imprimirLista(const string &titulo, const vector<string> &itens);

int main(int argc, char *argv[])
{
    string caminhoTexto;
    if (argc > 1)
    {
        caminhoTexto = argv[1];
    }
    else
    {
        caminhoTexto = resolverCaminho("../dados/poema.txt", "dados/poema.txt");
    }

    string caminhoDicionario;
    if (argc > 2)
    {
        caminhoDicionario = argv[2];
    }
    else
    {
        caminhoDicionario = resolverCaminho("../dados/dicionario.txt", "dados/dicionario.txt");
    }

    string texto;
    if (!lerArquivo(caminhoTexto, texto))
    {
        cerr << "Erro ao abrir o arquivo de texto: " << caminhoTexto << "\n";
        return 1;
    }

    cout << "Texto carregado: " << caminhoTexto << "\n";

    vector<string> dicionario;
    if (!carregarDicionario(caminhoDicionario, dicionario))
    {
        cerr << "Erro ao abrir o arquivo de dicionário: " << caminhoDicionario << "\n";
        return 1;
    }

    int opcao = 0;
    do
    {
        cout << "\nEscolha uma opção:\n"
             << "  1 - Marcar erros ortográficos no texto do arquivo\n"
             << "  2 - Digitar um texto e verificar erros ortográficos\n"
             << "  3 - Buscar palavra no texto (KMP)\n"
             << "  4 - Buscar padrão com coringa (*)\n"
             << "  5 - Minerar dados (e-mails, datas e telefones)\n"
             << "  0 - Sair\n"
             << "Opção: ";

        cin >> opcao;
        cin.ignore();

        switch (opcao)
        {
            case 1:
            {
                vector<ErroOrtografico> erros = verificarOrtografia(texto, dicionario);
                if (!erros.empty())
                {
                    cout << "\nDeseja ver sugestões de correção? (s/n): ";
                    char resposta;
                    cin >> resposta;
                    cin.ignore();

                    if (resposta == 's' || resposta == 'S')
                    {
                        mostrarSugestoesCorrecao(erros, dicionario);
                    }
                    else
                    {
                        cout << "Voltando ao menu...\n";
                    }
                }
                break;
            }
            case 2:
            {
                vector<ErroOrtografico> erros = verificarOrtografiaDigitada(dicionario);
                if (!erros.empty())
                {
                    cout << "\nDeseja ver sugestões de correção? (s/n): ";
                    char resposta;
                    cin >> resposta;
                    cin.ignore();

                    if (resposta == 's' || resposta == 'S')
                    {
                        mostrarSugestoesCorrecao(erros, dicionario);
                    }
                    else
                    {
                        cout << "Voltando ao menu...\n";
                    }
                }
                break;
            }
            case 3:
                buscaKMP(texto);
                break;
            case 4:
                executarBuscaCoringa(texto);
                break;
            case 5:
                executarMineracao(texto);
                break;
            case 0:
                cout << "Saindo...\n";
                break;
            default:
                cout << "Opção inválida.\n";
                break;
        }
    } while (opcao != 0);

    return 0;
}

void executarBuscaCoringa(const string &texto)
{
    while (true)
    {
        cout << "\nDigite o padrão com coringa * (Enter vazio para voltar ao menu): ";
        string padrao;
        if (!getline(cin, padrao) || padrao.empty())
            break;

        istringstream fluxo(texto);
        vector<int> resultado = buscarComCoringa(fluxo, padrao);

        cout << "Quantidade de ocorrências: " << resultado.size() << "\n";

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
}

void executarMineracao(const string &texto)
{
    istringstream fluxo(texto);
    vector<string> emails, datas, telefones;

    minerarDados(fluxo, emails, datas, telefones);

    ordenarERemoverDuplicatas(emails);
    ordenarERemoverDuplicatas(datas, true);
    ordenarERemoverDuplicatas(telefones);

    imprimirLista("E-mails encontrados", emails);
    imprimirLista("Datas encontradas", datas);
    imprimirLista("Telefones encontrados", telefones);
}

void imprimirLista(const string &titulo, const vector<string> &itens)
{
    cout << "\n--- " << titulo << " (" << itens.size() << ") ---\n";
    if (itens.empty())
    {
        cout << "Nenhum registro encontrado.\n";
        return;
    }

    for (size_t i = 0; i < itens.size(); i++)
    {
        cout << "- " << itens[i] << "\n";
    }
}