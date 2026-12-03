# PROJETO INTEGRADOR - GRUPO 2 - FASE 2

Projeto acadêmico desenvolvido por estudantes de Ciência da Computação com o intuito de desenvolver uma base experimental para análise de dependências de software e gerenciadores de pacote por meio de grafos direcionados.
O foco da fase atual é modelar um conjunto de pacotes como digrafo, detectar ciclos, calcular camadas de instalação, o caminho crítico de compilação e um Vertex Cover, e comparar a representação em lista com a matriz de adjacência.

## Alunos

| Nome | Matrícula |
|----------|----------|
| André Lopes Solla Karl  |  2422130012  |
| Emille Souza Brault | 2422130015 |
| João Pedro Oliveira Braga | 2422130019  |

## Funcionamento
* Ler o CSV de pacotes (software_dependencies_1000.csv) e construir o digrafo em lista de adjacência.

* Verificar ciclos: grafo original, com ciclo artificial inserido e após removê-lo.

* Calcular as camadas de instalação (ordenação topológica de Kahn).

* Calcular o maior caminho (caminho crítico de compilação) a partir dos pacotes de grau de entrada zero.

* Converter a lista em matriz de adjacência e comparar o número de arestas.

* Calcular e validar o Vertex Cover.

* Mostrar resultados no terminal e gerar results.txt

## Requisitos

* Compilador C (GCC ou outros).
* Terminal (Gitbash, powershell etc).
* Arquivo de dataset .csv (`software_dependencies_1000.csv`) disponível na raiz do projeto.
  
## Modo de uso:

* Copie o template do repositório.

* Clone o Repositório na sua máquina local.
 No terminal, execute:
 `git clone https://github.com/AndreKarl019/PI-Grafos`
Esse comando vai clonar o projeto para sua máquina.

* Mantenha o dataset na raiz do projeto (o programa abre o arquivo pelo nome `software_dependencies_1000.csv`).

* Compile e execute o programa a partir da raiz do projeto.

# Pastas

| Pastas | Descrição |
|----------|----------|
| include | arquivos de cabeçalho do projeto |
| src | código fonte  |
| testes | teste de função das headers |

## Raiz do projeto
contém o programa principal, o dataset e os arquivos de apoio.

| Arquivos | Descrição |
|----------|----------|
| main.c | código principal do programa |
| software_dependencies_1000.csv | dataset: 1000 pacotes sintéticos com id, nome, tempo de compilação e lista de dependências |
| results.txt | resultados gerados pela execução do programa |
| Makefile | compilação do projeto |
| Artigo Projeto Integrador Grafos.pdf | artigo científico do projeto |
| LICENSE | licença do projeto |


## include/
contém as headers a serem utilizadas no programa.

| Arquivos | Descrição |
|----------|----------|
| analise.h |  header com as funções de medição de tempo e de memória  |
| ciclos.h |  header com as funções de detecção, inserção e remoção de ciclos  |
| DigrafoLista.h |  header com a estrutura do digrafo em lista e as funções de leitura do CSV  |
| layeredKahn.h |  header com a função de ordenação por camadas (Kahn)  |
| maiorCaminho.h |  header com as funções de maior caminho (caminho crítico)  |
| matriz.h |  header com a matriz de adjacência e a conversão a partir da lista  |
| vertexCover.h |  header com a função de Vertex Cover  |

## src/
contém todos os arquivos .c com exceção da main.

| Arquivos | Descrição |
|----------|----------|
| analise.c  |  código de cronômetro (`clock_gettime`) e cálculo de memória da lista |
| ciclo.c  |  código de detecção de ciclos por busca em profundidade |
| DigrafoLista.c  |  código de construção do digrafo e leitura das dependências do CSV |
| layeredKahn.c  |  código de ordenação topológica por camadas |
| maiorCaminho.c  |  código de cálculo do maior caminho a partir de cada origem |
| matriz.c  |  código de conversão da lista em matriz de adjacência |
| vertexCover.c  |  código do Vertex Cover guloso por maior grau |

## testes/
contém todos os testes dos códigos.

| Arquivos | Descrição |
|----------|----------|
| teste_analise.c  | teste do código de medição de tempo e memória |
| teste_ciclos.c  | teste do código de detecção de ciclos  |
| teste_DigrafoLista.c  |  teste do código de construção do digrafo  |
| teste_layeredKahn.c  |  teste do código de ordenação por camadas  |
| teste_maiorCaminho.c  |  teste do código de maior caminho  |
| teste_matriz.c  |  teste do código de conversão para matriz  |
| teste_vertexCover.c  |  teste do código de Vertex Cover  |

## main.c
código principal: executa as seis etapas (construção, ciclos, camadas, maior caminho, matriz e Vertex Cover) e grava results.txt na pasta de execução

*Link do Github*
[Link](https://github.com/AndreKarl019/PI-Grafos)
