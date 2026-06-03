#include <iostream>
#include <string>
#include <fstream>
using namespace std;
#include <ctime>

int main()
{
    // Entrada
    string nomes[20];
    int qtdAlunos;
    float notas[20][5];
    float media[20];
    int qtdDisciplinas;
    int opcaoInicial;

    do
    {
        // LEITURA DE ALUNOS (Commit)
        cout << "\n=== SISTEMAS DE NOTAS 4.0 ===" << endl;
        cout << "1 - Novo Relatorio" << endl;
        cout << "2 - Ver Relatorio" << endl;
        cout << "3 - Sobre meu Sistema" << endl;
        cout << "4 - Sair do Sistema" << endl; 
        cout << "Escolha uma opcao: ";
        cin >> opcaoInicial;

        // LEITURA DE ARQUIVO (Commit 5)
        if (opcaoInicial == 2)
        {
            ifstream leitura("Relatorio.txt");
            if (leitura.is_open())
            {
                string linha;
                cout << "\n";
                while (getline(leitura, linha))
                {
                    cout << linha << endl;
                }
                leitura.close();
            }
            else
            {
                cout << " Nenhum Relatorio encontrado" << endl;
            }
        }

        // SOBRE O SISTEMA
        else if (opcaoInicial == 3)
        {
            cout << "\n === SOBRE === " << endl;
            cout << " Sistema de Notas v4.1 " << endl;
            cout << " Desenvolvido por: Seu Nome " << endl;
            cout << " Turma: LOPAL 2026 - SENAI-SP " << endl;
        }

        // NOVO RELATÓRIO (Opção 1)
        else if (opcaoInicial == 1)
        {

            do
            {
                cout << "\nQuantidade de alunos (1 a 20): ";
                cin >> qtdAlunos;
            } while (qtdAlunos < 1 || qtdAlunos > 20);

            cin.ignore(); 

            for (int i = 0; i < qtdAlunos; i++)
            {
                cout << "Nome do aluno " << i + 1 << ": ";
                getline(cin, nomes[i]);
            }

            // NOTAS E MÉDIAS (Commit 2)
            do
            {
                cout << "Quantidade de disciplinas(1 a 5): ";
                cin >> qtdDisciplinas;
            } while (qtdDisciplinas < 1 || qtdDisciplinas > 5);

            for (int i = 0; i < qtdAlunos; i++)
            {
                cout << "\nNotas de " << nomes[i] << ": " << endl;
                float soma = 0;

                for (int j = 0; j < qtdDisciplinas; j++)
                {
                    do
                    {
                        cout << "  Disciplina " << j + 1 << " (Nota de 0 a 10): ";
                        cin >> notas[i][j];
                    } while (notas[i][j] < 0 || notas[i][j] > 10);

                    soma += notas[i][j];
                }

                media[i] = soma / qtdDisciplinas;
            }

            // Saida
            cout << "\nAlunos cadastrados: " << endl;
            for (int i = 0; i < qtdAlunos; i++)
            {
                cout << " " << i + 1 << ". " << nomes[i] << endl;
            }

            // CLASSIFICAÇÃO E RELATÓRIO (Commit 3)
            cout << "\n=== RELATORIO ===" << endl; 
            int aprovados = 0, recuperacao = 0, reprovados = 0;

            for (int i = 0; i < qtdAlunos; i++)
            {
                cout << nomes[i] << " - Media: " << media[i] << " - ";

                if (media[i] >= 7.0)
                {
                    cout << "Aprovado" << endl;
                    aprovados++;
                }
                else if (media[i] >= 5.0)
                {
                    cout << "Recuperacao" << endl;
                    recuperacao++;
                }
                else
                {
                    cout << "Reprovado" << endl;
                    reprovados++;
                }
            }

            cout << "\n=== RESUMO DO SISTEMA ===" << endl;
            cout << "Alunos Aprovados: " << aprovados << endl;
            cout << "Alunos em Recuperacao: " << recuperacao << endl;
            cout << "Alunos Reprovados: " << reprovados << endl;

            // SALVAR EM ARQUIVO (Commit 4)
            ofstream arquivo("Relatorio.txt");

            if (arquivo.is_open())
            {
                arquivo << "=== RELATORIO ===" << endl;

                time_t agora = time(0);
                char* dataHora = ctime(&agora);
                arquivo << "Data do relatorio: " << dataHora << endl;

                for (int i = 0; i < qtdAlunos; i++)
                {
                    arquivo << nomes[i] << " Media:" << media[i] << " - ";
                    if (media[i] >= 7)
                    {
                        arquivo << "Aprovado" << endl;
                    }
                    else if (media[i] >= 5)
                    {
                        arquivo << " Recuperacao" << endl;
                    }
                    else
                    {
                        arquivo << " Reprovado" << endl;
                    }
                }
                arquivo << "\nResumo: " << aprovados << " aprovados, " << recuperacao << " Em recuperacao, " << reprovados << " reprovados. " << endl;

                arquivo.close();
                cout << "\nRelatorio salvo em Relatorio.txt" << endl;
            }
            else
            {
                cout << "Erro ao criar arquivo." << endl;
            }
        }

        // OPÇÃO DE SAÍDA
        else if (opcaoInicial == 4)
        {
            cout << "\nSaindo do sistema... Ate logo!" << endl;
        }

        // CASO DIGITE UMA OPÇÃO INVÁLIDA
        else
        {
            cout << "\nOpcao invalida! Tente novamente." << endl;
        }

    } while (opcaoInicial != 4); 

    return 0;
}