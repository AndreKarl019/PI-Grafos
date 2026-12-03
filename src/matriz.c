#include <stdlib.h>
#include "../include/digrafolista.h"
#include "../include/matriz.h"

GrafoMatriz * listaParaMatriz(Digrafo *g){
    GrafoMatriz *r = malloc(sizeof(GrafoMatriz));
    
    r->tamanho = g->tamanho;
    int t = r->tamanho;
    r->aresta = malloc(sizeof(int*) * t);

    for(int i = 0; i < t; i++){
        r->aresta[i] = calloc(t, sizeof(int));
    }

    for(int i = 0; i<g->tamanho; i++){
        No* v = g->digrafo[i].lista;
        while(v!=NULL){
            r->aresta[i][v->vertice] = 1;
            v = v->proximo;
        }
    }
    return r;
}

void liberaMatriz(GrafoMatriz *g){
    if(g == NULL) return;

    for(int i = 0; i < g->tamanho; i++){
        free(g->aresta[i]);
    }

    free(g->aresta);
    free(g);
}