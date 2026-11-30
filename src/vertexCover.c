
#include <stdio.h>
#include <stdlib.h>
#include "../include/vertexCover.h"

typedef struct {
    int u;
    int v;
    int coberta;
} Aresta;

void vertexCover(VerticeCamada *c, Digrafo *g, int *resultado) {

    int n = g->tamanho;
    int qtdArestas = 0;

    // Reinicia o resultado
    for (int i = 0; i < n; i++) {
        resultado[i] = 0;
    }

    // Registra a camada de cada vértice
    int *camada = malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        camada[c[i].id] = c[i].camada;
    }

    // Conta as arestas
    for (int i = 0; i < n; i++) {
        No *v = g->digrafo[i].lista;

        while (v != NULL) {
            qtdArestas++;
            v = v->proximo;
        }
    }

    // Armazena todas as arestas
    Aresta *arestas = malloc(qtdArestas * sizeof(Aresta));

    int pos = 0;

    for (int i = 0; i < n; i++) {
        No *v = g->digrafo[i].lista;

        while (v != NULL) {
            arestas[pos].u = i;
            arestas[pos].v = v->vertice - 1;
            arestas[pos].coberta = 0;

            pos++;
            v = v->proximo;
        }
    }

    int *grau = calloc(n, sizeof(int));
    int selecionados = 0;
    int cobertas = 0;

    printf("Iniciando Vertex Cover...\n");

    // Continua enquanto houver arestas descobertas
    while (cobertas < qtdArestas) {

        // Recalcula os graus considerando apenas arestas descobertas
        for (int i = 0; i < n; i++) {
            grau[i] = 0;
        }

        for (int i = 0; i < qtdArestas; i++) {
            if (!arestas[i].coberta) {
                grau[arestas[i].u]++;
                grau[arestas[i].v]++;
            }
        }

        // Escolhe o vértice com maior grau
        int escolhido = -1;
        int maiorGrau = 0;

        for (int i = 0; i < n; i++) {

            if (resultado[i]) {
                continue;
            }

            if (grau[i] > maiorGrau) {
                maiorGrau = grau[i];
                escolhido = i;
            }
            else if (grau[i] == maiorGrau &&
                     grau[i] > 0 &&
                     escolhido != -1 &&
                     camada[i] > camada[escolhido]) {

                escolhido = i;
            }
        }

        // Não deveria acontecer enquanto houver arestas descobertas
        if (escolhido == -1) {
            printf("ERRO: existem arestas sem cobertura.\n");
            break;
        }

        // Seleciona o vértice
        resultado[escolhido] = 1;
        selecionados++;

        // Marca todas as arestas incidentes como cobertas
        for (int i = 0; i < qtdArestas; i++) {

            if (!arestas[i].coberta &&
                (arestas[i].u == escolhido ||
                 arestas[i].v == escolhido)) {

                arestas[i].coberta = 1;
                cobertas++;
            }
        }

        printf("Selecionado: %d | Camada: %d | Grau: %d | Cobertura: %d/%d\n",
               escolhido + 1,
               camada[escolhido],
               maiorGrau,
               cobertas,
               qtdArestas);
    }

    printf("\nVertex Cover finalizado.\n");
    printf("Vertices selecionados: %d\n", selecionados);
    printf("Arestas cobertas: %d/%d\n", cobertas, qtdArestas);

    free(camada);
    free(arestas);
    free(grau);
}
