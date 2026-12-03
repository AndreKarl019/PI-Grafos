#include "../include/layeredKahn.h"
#include "../include/DigrafoLista.h"
#include <stdlib.h>
#include <stdio.h>

VerticeCamada *layeredKahn(Digrafo *g) {
    int *grauEntrada = calloc(g->tamanho, sizeof(int));
    int *inserido = calloc(g->tamanho, sizeof(int));
    VerticeCamada *resultado = malloc(sizeof(VerticeCamada) * g->tamanho);

    if (grauEntrada == NULL || inserido == NULL || resultado == NULL) {
        free(grauEntrada);
        free(inserido);
        free(resultado);
        return NULL;
    }

    int processados = 0;
    int camada = 0;

    // 1) Calcula o grau de entrada
    for (int i = 0; i < g->tamanho; i++) {
        No *v = g->digrafo[i].lista;

        while (v != NULL) {
            grauEntrada[v->vertice]++;
            v = v->proximo;
        }
    }

    // 2) Processa as camadas
    while (1) {
        int inicio = processados;

        // 3) Seleciona os vértices com grau de entrada zero
        for (int i = 0; i < g->tamanho; i++) {
            if (grauEntrada[i] == 0 && !inserido[i]) {
                resultado[processados].id = i;
                resultado[processados].camada = camada;

                inserido[i] = 1;
                processados++;
            }
        }

        // Nenhum vértice novo encontrado
        if (processados == inicio) {
            break;
        }

        // 4) Decrementa o grau de entrada dos vizinhos
        for (int i = inicio; i < processados; i++) {
            int id = resultado[i].id;
            No *v = g->digrafo[id].lista;

            while (v != NULL) {
                grauEntrada[v->vertice]--;
                v = v->proximo;
            }
        }

        camada++;
    }

    printf("Processados: %d de %d\n", processados, g->tamanho);

    free(grauEntrada);
    free(inserido);

    if (processados != g->tamanho) {
        free(resultado);
        return NULL;
    }

    return resultado;
}
