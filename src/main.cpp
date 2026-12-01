#include <iostream>
#include <string>
#include <vector>

#include "kmp.h"
#include "ortografia.h"
#include "texto.h"

using namespace std;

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
