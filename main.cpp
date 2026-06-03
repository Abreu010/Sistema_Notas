#include <iostream>
#include <string>
#include <fstream>
#include <ctime>

using namespace std;

int main()
{
    // Entrada
    string nomes[20];
    int qtdAlunos = 0; 
    float notas[20][5];
    float media[20];
    int qtdDisciplinas = 0;
    int opcaoInicial;

    do
    {
        // LEITURA DE ALUNOS
        cout << "\n=== SISTEMAS DE NOTAS 4.0 ===" << endl;
        cout << "1 - Novo Relatorio" << endl;
        cout << "2 - Ver Relatorio" << endl;
        cout << "3 - Sobre meu Sistema" << endl;
        cout << "4 - Relatorio de Reprovados" << endl;  
        cout << "5 - Sair do Sistema" << endl;        
        cout << "Escolha uma opcao: ";
        cin >> opcaoInicial;

        // LEITURA DE ARQUIVO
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

        // RELATÓRIO DE REPROVADOS 
        else if (opcaoInicial == 4)
        {
            if (qtdAlunos == 0)
            {
                cout << "\n[Erro] Nenhum dado de aluno cadastrado no sistema ainda. Use a opcao 1 primeiro." << endl;
            }
            else
            {
                ofstream arqReprovados("reprovados.txt");
                if (arqReprovados.is_open())
                {
                    arqReprovados << "=== RELATORIO DE REPROVADOS ===" << endl;
                    int contReprovados = 0;

                    for (int i = 0; i < qtdAlunos; i++)
                    {
                        // Apenas alunos com média menor que 5
                        if (media[i] < 5.0)
                        {
                            arqReprovados << "Aluno: " << nomes[i] << " - Media: " << media[i] << endl;
                            contReprovados++;
                        }
                    }

                    if (contReprovados == 0)
                    {
                        arqReprovados << "Nenhum aluno reprovado no sistema." << endl;
                    }

                    arqReprovados.close();
                    cout << "\nRelatorio de reprovados gerado com sucesso em 'reprovados.txt'!" << endl;
                }
                else
                {
                    cout << "Erro ao criar o arquivo de reprovados." << endl;
                }
            }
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

            // NOTAS E MÉDIAS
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

            // CLASSIFICAÇÃO E RELATÓRIO
            cout << "\n=== RELATORIO ===" << endl; 
            int aprovados = 0, recuperacao = 0, reprovados = 0;
            
            // Variáveis para guardar os índices do maior e menor 
            int indiceMaior = 0;
            int indiceMenor = 0;

            for (int i = 0; i < qtdAlunos; i++)
            {
                cout << nomes[i] << " - Media: " << media[i] << " - ";

                // Verifica maior e menor média conforme percorre o vetor
                if (media[i] > media[indiceMaior])
                {
                    indiceMaior = i;
                }
                if (media[i] < media[indiceMenor])
                {
                    indiceMenor = i;
                }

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

            // Exibição do Destaque de Notas 
            cout << "\nMaior media: " << nomes[indiceMaior] << " (" << media[indiceMaior] << ")" << endl;
            cout << "Menor media: " << nomes[indiceMenor] << " (" << media[indiceMenor] << ")" << endl;

            cout << "\n=== RESUMO DO SISTEMA ===" << endl;
            cout << "Alunos Aprovados: " << aprovados << endl;
            cout << "Alunos em Recuperacao: " << recuperacao << endl;
            cout << "Alunos Reprovados: " << reprovados << endl;

            // SALVAR EM ARQUIVO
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
                
                // Também adicionando os destaques no arquivo salvo para completude
                arquivo << "\nMaior media: " << nomes[indiceMaior] << " (" << media[indiceMaior] << ")" << endl;
                arquivo << "Menor media: " << nomes[indiceMenor] << " (" << media[indiceMenor] << ")" << endl;

                arquivo << "\nResumo: " << aprovados << " aprovados, " << recuperacao << " Em recuperacao, " << reprovados << " reprovados. " << endl;

                arquivo.close();
                cout << "\nRelatorio salvo em Relatorio.txt" << endl;
            }
            else
            {
                cout << "Erro ao criar arquivo." << endl;
            }
        }

        // OPÇÃO DE SAÍDA (Alterada para 5)
        else if (opcaoInicial == 5)
        {
            cout << "\nSaindo do sistema... Ate logo!" << endl;
        }

        // CASO DIGITE UMA OPÇÃO INVÁLIDA
        else
        {
            cout << "\nOpcao invalida! Tente novamente." << endl;
        }

    } while (opcaoInicial != 5); 

    return 0;
}