#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "include/DigrafoLista.h"
#include "include/analise.h"
#include "include/ciclos.h"
#include "include/layeredKahn.h"
#include "include/maiorCaminho.h"
#include "include/matriz.h"
#include "include/vertexCover.h"

/*
 * Arquivo CSV usado pelo projeto.
 * Altere somente este caminho caso o CSV esteja em outra pasta.
 */
#define ARQUIVO_CSV "software_dependencies_1000.csv"
#define ARQUIVO_RESULTADOS "results.txt"

/* Escreve a mesma informação no terminal e em results.txt. */
#define REGISTRA(...) do {                 \
    printf(__VA_ARGS__);                   \
    fprintf(resultados, __VA_ARGS__);      \
} while (0)

/* Conta os vértices representados pelas linhas do CSV, ignorando o cabeçalho. */
static int contar_linhas_csv(const char *filename) {
    FILE *arquivo = fopen(filename, "r");
    if (arquivo == NULL) return -1;

    char buffer[1024];
    int linhas = 0;

    if (fgets(buffer, sizeof(buffer), arquivo) == NULL) {
        fclose(arquivo);
        return 0;
    }

    while (fgets(buffer, sizeof(buffer), arquivo) != NULL) {
        if (buffer[0] != '\n' && buffer[0] != '\r' && buffer[0] != '\0') {
            linhas++;
        }
    }

    fclose(arquivo);
    return linhas;
}

/* Conta as arestas armazenadas na lista de adjacência. */
static int contar_arestas_lista(const Digrafo *g) {
    int total = 0;

    for (int i = 0; i < g->tamanho; i++) {
        No *v = g->digrafo[i].lista;
        while (v != NULL) {
            total++;
            v = v->proximo;
        }
    }

    return total;
}

/*
 * Teste independente da cobertura: uma aresta u -> v está coberta
 * quando pelo menos um dos extremos foi selecionado.
 *
 * A função não altera o grafo nem o vetor resultado.
 */
static int contar_arestas_nao_cobertas(Digrafo *g, int *resultado,
                                       FILE *saida) {
    int nao_cobertas = 0;

    for (int i = 0; i < g->tamanho; i++) {
        No *v = g->digrafo[i].lista;

        while (v != NULL) {
            int destino = v->vertice - 1;

            if (resultado[i] != 1 && resultado[destino] != 1) {
                fprintf(saida, "  Aresta nao coberta: %d -> %d\n",
                        i + 1, v->vertice);
                nao_cobertas++;
            }

            v = v->proximo;
        }
    }

    return nao_cobertas;
}

/* Conta quantos vértices foram selecionados no vetor de Vertex Cover. */
static int contar_selecionados(int *resultado, int n) {
    int total = 0;

    for (int i = 0; i < n; i++) {
        if (resultado[i] == 1) total++;
    }

    return total;
}

int main(void) {
    FILE *resultados = fopen(ARQUIVO_RESULTADOS, "w");
    if (resultados == NULL) {
        perror("Nao foi possivel criar results.txt");
        return 1;
    }

    REGISTRA("==================================================\n");
    REGISTRA("       RESULTADOS DA ANALISE DO GRAFO\n");
    REGISTRA("==================================================\n");
    REGISTRA("Arquivo de entrada: %s\n\n", ARQUIVO_CSV);

    Digrafo *g = NULL;
    VerticeCamada *c = NULL;
    int *origens = NULL;
    int *saidas = NULL;
    float *distancias = NULL;
    int *resultado = NULL;
    GrafoMatriz *m = NULL;

    /* =========================================================
       1. CONSTRUCAO DO GRAFO
       O tempo inclui: contagem das linhas, alocacao, leitura do
       CSV e montagem das listas de adjacencia.
       ========================================================= */
    REGISTRA("1. CONSTRUCAO DO GRAFO\n");

    struct timespec inicio = iniciar_cronometro();
    
    int total_vertices = contar_linhas_csv(ARQUIVO_CSV);
    if (total_vertices <= 0) {
        REGISTRA("ERRO: CSV vazio ou nao encontrado.\n");
        fclose(resultados);
        return 1;
    }

    g = criar_digrafo(total_vertices);
    if (g == NULL) {
        REGISTRA("ERRO: nao foi possivel alocar o digrafo.\n");
        fclose(resultados);
        return 1;
    }

    FILE *arquivo = fopen(ARQUIVO_CSV, "r");
    if (arquivo == NULL) {
        REGISTRA("ERRO: nao foi possivel abrir o CSV para leitura.\n");
        fclose(resultados);
        return 1;
    }

    montar_digrafo(arquivo, g);
    fclose(arquivo);

    montar_listaDependencias(g);

    double tempo_construcao = finalizar_cronometro(inicio);
    int total_arestas = contar_arestas_lista(g);

    REGISTRA("Vertices carregados: %d\n", g->tamanho);
    REGISTRA("Arestas carregadas: %d\n", total_arestas);
    REGISTRA("Tempo de carga completa do CSV e construcao do grafo: %.6f ms\n\n",
             tempo_construcao);

    /* =========================================================
       2. VERIFICACAO DE CICLO
       Testa o grafo original, injeta o ciclo artificial usado em
       teste_ciclos.c, testa novamente e remove o ciclo.
       ========================================================= */
    REGISTRA("2. VERIFICACAO DE CICLO\n");

    inicio = iniciar_cronometro();
    int ciclo_original = detectaCiclo(g);
    double tempo_ciclo_original = finalizar_cronometro(inicio);

    REGISTRA("Grafo original: ciclo detectado = %d\n", ciclo_original);
    REGISTRA("Tempo para verificar o grafo original: %.6f ms\n",
             tempo_ciclo_original);

    if (g->tamanho >= 11) {
        inicio = iniciar_cronometro();
        Aresta **arestas_ciclo = inseriCiclo(g);
        double tempo_injecao = finalizar_cronometro(inicio);

        inicio = iniciar_cronometro();
        int ciclo_injetado = detectaCiclo(g);
        double tempo_teste_injetado = finalizar_cronometro(inicio);

        inicio = iniciar_cronometro();
        removeCiclo(g, arestas_ciclo);
        double tempo_remocao = finalizar_cronometro(inicio);

        inicio = iniciar_cronometro();
        int ciclo_apos_remocao = detectaCiclo(g);
        double tempo_teste_restaurado = finalizar_cronometro(inicio);

        REGISTRA("Teste com ciclo artificial: ciclo detectado = %d\n",
                 ciclo_injetado);
        REGISTRA("Teste apos remover o ciclo: ciclo detectado = %d\n",
                 ciclo_apos_remocao);
        REGISTRA("Tempo para inserir ciclo artificial: %.6f ms\n",
                 tempo_injecao);
        REGISTRA("Tempo para detectar ciclo artificial: %.6f ms\n",
                 tempo_teste_injetado);
        REGISTRA("Tempo para remover ciclo artificial: %.6f ms\n",
                 tempo_remocao);
        REGISTRA("Tempo para verificar o grafo restaurado: %.6f ms\n",
                 tempo_teste_restaurado);
    } else {
        REGISTRA("Teste artificial ignorado: o grafo possui menos de 11 vertices.\n");
    }

    REGISTRA("\n");

    /* =========================================================
       3. ORDENACAO EM CAMADAS DE KAHN
       ========================================================= */
    REGISTRA("3. ORDENACAO POR CAMADAS DE KAHN\n");

    inicio = iniciar_cronometro();
    c = layeredKahn(g);
    double tempo_kahn = finalizar_cronometro(inicio);

    if (c == NULL) {
        REGISTRA("ERRO: layeredKahn retornou NULL.\n");
        goto limpeza;
    }

    int maior_camada = -1;
    for (int i = 0; i < g->tamanho; i++) {
        if (c[i].camada > maior_camada) {
            maior_camada = c[i].camada;
        }
    }

    int quantidade_camadas = maior_camada + 1;
    int *elementos_por_camada = calloc(
        quantidade_camadas > 0 ? quantidade_camadas : 1, sizeof(int));

    if (elementos_por_camada == NULL) {
        REGISTRA("ERRO: falha ao alocar contagem das camadas.\n");
        goto limpeza;
    }

    for (int i = 0; i < g->tamanho; i++) {
        if (c[i].camada >= 0 && c[i].camada < quantidade_camadas) {
            elementos_por_camada[c[i].camada]++;
        }
    }

    REGISTRA("Quantidade de camadas: %d\n", quantidade_camadas);
    REGISTRA("Tempo de execucao do layeredKahn: %.6f ms\n", tempo_kahn);
    REGISTRA("Quantidade de vertices por camada:\n");

    for (int camada = 0; camada < quantidade_camadas; camada++) {
        REGISTRA("  Camada %d: %d vertices\n",
                 camada, elementos_por_camada[camada]);
    }

    free(elementos_por_camada);
    REGISTRA("\n");

    /* =========================================================
       4. MAIOR CAMINHO
       A implementacao existente retorna, para cada origem de grau
       zero, o destino final e o custo acumulado. Ela nao retorna
       a sequencia completa de vertices do percurso.
       ========================================================= */
    REGISTRA("4. MAIOR CAMINHO\n");

    int quantidade_origens = 0;

    inicio = iniciar_cronometro();
    origens = entradas(g, &quantidade_origens);
    double tempo_busca_origens = finalizar_cronometro(inicio);

    REGISTRA("Origens com grau de entrada zero: %d\n", quantidade_origens);
    REGISTRA("Tempo para identificar as origens: %.6f ms\n",
             tempo_busca_origens);

    if (quantidade_origens > 0 && origens != NULL) {
        saidas = malloc(sizeof(int) * quantidade_origens);
        distancias = malloc(sizeof(float) * quantidade_origens);

        if (saidas == NULL || distancias == NULL) {
            REGISTRA("ERRO: falha ao alocar vetores do maior caminho.\n");
            goto limpeza;
        }

        inicio = iniciar_cronometro();
        maiorCaminho(g, origens, saidas, quantidade_origens, distancias);
        double tempo_maior_caminho = finalizar_cronometro(inicio);

        REGISTRA("Tempo de execucao do maiorCaminho: %.6f ms\n",
                 tempo_maior_caminho);
        REGISTRA("Resultados por origem (origem, destino final, custo):\n");

        for (int i = 0; i < quantidade_origens; i++) {
            REGISTRA("  %d -> %d | custo: %.9f\n",
                     origens[i], saidas[i], distancias[i]);
        }

        int indice_maior = achar_maior(origens, distancias,
                                       quantidade_origens);

        if (indice_maior >= 0 && indice_maior < quantidade_origens) {
            REGISTRA("Maior caminho encontrado:\n");
            REGISTRA("  Origem: %d\n", origens[indice_maior]);
            REGISTRA("  Destino final: %d\n", saidas[indice_maior]);
            REGISTRA("  Gasto total: %.9f\n", distancias[indice_maior]);
        }
    } else {
        REGISTRA("Nenhuma origem de grau zero foi encontrada.\n");
    }

    REGISTRA("\n");

    /* =========================================================
       5. CONVERSAO DA LISTA DE ADJACENCIA PARA MATRIZ
       ========================================================= */
    REGISTRA("5. CONVERSAO PARA MATRIZ\n");

    inicio = iniciar_cronometro();
    m = listaParaMatriz(g);
    double tempo_matriz = finalizar_cronometro(inicio);

    if (m == NULL) {
        REGISTRA("ERRO: listaParaMatriz retornou NULL.\n");
        goto limpeza;
    }

    int arestas_matriz = 0;
    for (int i = 0; i < m->tamanho; i++) {
        for (int j = 0; j < m->tamanho; j++) {
            if (m->aresta[i][j] != 0) {
                arestas_matriz++;
            }
        }
    }

    REGISTRA("Dimensao da matriz: %d x %d\n", m->tamanho, m->tamanho);
    REGISTRA("Arestas representadas na matriz: %d\n", arestas_matriz);
    REGISTRA("Tempo para converter lista em matriz: %.6f ms\n",
             tempo_matriz);
    REGISTRA("Diferenca entre arestas da lista e da matriz: %d\n",
             total_arestas - arestas_matriz);
    REGISTRA("\n");

    /* =========================================================
       6. VERTEX COVER
       ========================================================= */
    REGISTRA("6. VERTEX COVER\n");

    resultado = calloc(g->tamanho, sizeof(int));
    if (resultado == NULL) {
        REGISTRA("ERRO: falha ao alocar vetor de resultado do Vertex Cover.\n");
        goto limpeza;
    }

    inicio = iniciar_cronometro();
    vertexCover(c, g, resultado);
    double tempo_vertex_cover = finalizar_cronometro(inicio);

    int vertices_selecionados = contar_selecionados(resultado, g->tamanho);

    REGISTRA("Tempo de execucao do vertexCover: %.6f ms\n",
             tempo_vertex_cover);
    REGISTRA("Quantidade de vertices selecionados: %d\n",
             vertices_selecionados);
    REGISTRA("Conjunto encontrado (indices internos, id = vertice - 1):\n");

    for (int i = 0; i < g->tamanho; i++) {
        if (resultado[i] == 1) {
            REGISTRA("  %d", i);
        }
    }
    REGISTRA("\n");

    inicio = iniciar_cronometro();
    int arestas_nao_cobertas = contar_arestas_nao_cobertas(
        g, resultado, resultados);
    double tempo_validacao_cover = finalizar_cronometro(inicio);

    REGISTRA("Arestas nao cobertas: %d\n", arestas_nao_cobertas);
    REGISTRA("Validacao da cobertura: %s\n",
             arestas_nao_cobertas == 0 ? "COBERTURA VALIDA" : "COBERTURA INVALIDA");
    REGISTRA("Tempo para validar o Vertex Cover: %.6f ms\n",
             tempo_validacao_cover);

    REGISTRA("\n==================================================\n");
    REGISTRA("                 FIM DOS RESULTADOS\n");
    REGISTRA("==================================================\n");

limpeza:
    if (m != NULL) liberaMatriz(m);
    free(resultado);
    free(origens);
    free(saidas);
    free(distancias);
    free(c);

    /*
     * A estrutura Digrafo e suas listas internas sao mantidas conforme
     * a estrategia de liberacao ja existente no projeto. Nao foi
     * presumida uma funcao destrutora que nao aparece nos testes enviados.
     */

    fclose(resultados);
    return 0;
}
