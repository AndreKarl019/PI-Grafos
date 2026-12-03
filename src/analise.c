#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/analise.h"

struct timespec iniciar_cronometro() {
    struct timespec inicio;
    clock_gettime(CLOCK_MONOTONIC, &inicio);
    return inicio;
}

double finalizar_cronometro(struct timespec inicio) {
    struct timespec fim;
    clock_gettime(CLOCK_MONOTONIC, &fim);

    double segundos = fim.tv_sec - inicio.tv_sec;
    double nanossegundos = fim.tv_nsec - inicio.tv_nsec;

    return (segundos * 1000.0) + (nanossegundos / 1000000.0);
}

size_t calcular_memoria_digrafo(Digrafo *g) {
    if (!g) return 0;

    size_t total_bytes = 0;

    total_bytes += sizeof(Digrafo);

    total_bytes += g->tamanho * sizeof(Lista);

    for (int i = 0; i < g->tamanho; i++) {
        if (g->digrafo[i].nome != NULL) {
            total_bytes += strlen(g->digrafo[i].nome) + 1;
        }

        if (g->digrafo[i].dependencias != NULL) {
            total_bytes += g->digrafo[i].qtd_dependencias * sizeof(int);
        }

        No *atual = g->digrafo[i].lista;
        while (atual != NULL) {
            total_bytes += sizeof(No);
            atual = atual->proximo;
        }
    }

    return total_bytes;
}