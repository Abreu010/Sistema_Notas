# Sistema de Notas 4.1

Um sistema em linha de comando interativo, simples e eficiente para cadastrar alunos, processar notas de múltiplas disciplinas e gerar relatórios de desempenho escolar.

---

## Sobre o Projeto

O Sistema de Notas 4.0 foi desenvolvido para automatizar o cálculo de médias acadêmicas e categorizar a situação dos alunos em tempo real. Ele gera um resumo estatístico da turma e exporta os dados estruturados com carimbo de data/hora diretamente para um arquivo de texto local.

### Funcionalidades Principais

* **Menu Interativo:** Navegação via terminal simples e intuitiva (Criar Relatório, Ver Relatório, Sobre e Sair).
* **Entrada Consistente:** Validação de limites para quantidade de alunos (1 a 20), disciplinas (1 a 5) e notas (0 a 10).
* **Cálculo automatizado de Médias:** Processamento das notas informadas por aluno com base no número de disciplinas.
* **Classificação de Status:** Identificação automática da situação do aluno:
  * **Aprovado:** Média maior ou igual a 7.0
  * **Recuperação:** Média entre 5.0 e 6.9
  * **Reprovado:** Média menor que 5.0
* **Persistência de Dados:** Salvamento automático do último relatório gerado em um arquivo físico (Relatorio.txt), incluindo a data e hora exatas da criação.
* **Leitura de Relatórios:** Opção de visualizar o conteúdo do relatório salvo diretamente pelo terminal, sem precisar abrir o arquivo externamente.

---

## Tecnologias Utilizadas

| Camada / Componente | Tecnologia | Descrição |
| :--- | :--- | :--- |
| **Linguagem Principal** | C++ | Linguagem robusta para desenvolvimento do sistema via console. |
| **Biblioteca Padrão** | `<iostream>`, `<string>` | Manipulação de fluxos de entrada/saída e strings. |
| **Manipulação de Arquivos**| `<fstream>` (`ifstream` / `ofstream`) | Persistência de dados em arquivos de texto locais. |
| **Gestão de Tempo** | `<ctime>` | Captura do horário do sistema para registrar o momento da geração do relatório. |

---

## Estrutura do Relatório Gerado

O arquivo Relatorio.txt gerado pelo sistema segue a seguinte estrutura:

```text
=== RELATORIO ===
Data do relatorio: Wed Jun 03 09:00:00 2026
João - Media: 8.5 - Aprovado
Maria - Media: 6.2 - Recuperacao
Carlos - Media: 4.5 - Reprovado

Resumo: 1 aprovados, 1 Em recuperacao, 1 reprovados.
Como Compilar e Executar o Projeto
Pré-requisitos
Antes de começar, você precisará ter um compilador de C++ instalado em sua máquina (como o g++ do GCC ou o Clang).

Passo a Passo
Bash
# 1. Clone ou crie o arquivo com o código fonte (ex: main.cpp)

# 2. Compile o código utilizando o terminal
$ g++ main.cpp -o SistemaNotas

# 3. Execute a aplicação
# No Linux/macOS:
$ ./SistemaNotas

# No Windows (Command Prompt ou PowerShell):
$ SistemaNotas.exe
Informações de Desenvolvimento
Versão do Sistema: v4.1

Desenvolvido por: Seu Nome

Turma: LOPAL 2026 - SENAI-SP