#include "../include/DigrafoLista.h"
#include "../include/maiorCaminho.h"
#include <string.h>
#include <math.h>
#include <stdlib.h>


int *entradas(Digrafo *g, int *qtd){
    int *k = calloc(g->tamanho+1000, sizeof(int));


    for(int i = 0; i < g->tamanho; i++){
        No *v = g->digrafo[i].lista;

        while(v != NULL){
            k[v->vertice]++;
            v = v->proximo;
        }
    }


    int *entrada = calloc(g->tamanho+100, sizeof(int));

    
    

    *qtd = 0;


    for(int i = 0; i < g->tamanho; i++){
        if(k[i] == 0){
            entrada[(*qtd)++] = i;
        }
    }
    


    free(k);
    return entrada;
}

void maiorCaminho(Digrafo *g, int *entradas, int *saidas, int qtd, float *distancias){
    int capacidade = g->tamanho;
    for(int i = 0; i<qtd; i++){
        float dist[g->tamanho];
        for(int k = 0; k < g->tamanho; k++){
            dist[k] = -INFINITY;
        }

        dist[entradas[i]] = g->digrafo[entradas[i]].tempo_compilacao;
        int verticeDist = 0;
        float maiorDist = 0;
        int aux = 0;
        int proximos[g->tamanho];
        memset(proximos, 0, sizeof(int)*g->tamanho);

        No *p = g->digrafo[entradas[i]].lista;
        while(p!=NULL){
            dist[p->vertice] = dist[entradas[i]] + g->digrafo[p->vertice].tempo_compilacao;
            proximos[aux++] = p->vertice;
            p = p->proximo;
        }
    

        for(int j = 0; j<aux; j++){
            No *v = g->digrafo[proximos[j]].lista;
            while(v!=NULL){
                if(dist[v->vertice] < dist[proximos[j]]+g->digrafo[v->vertice].tempo_compilacao){
                    dist[v->vertice] = dist[proximos[j]] + g->digrafo[v->vertice].tempo_compilacao;
                    proximos[aux++] = v->vertice;
                    if( dist[v->vertice] > maiorDist){
                        maiorDist = dist[v->vertice];
                        verticeDist = v->vertice;
                    }
                }
                v = v->proximo;
            }

        }
            distancias[i] = maiorDist;
            saidas[i] = verticeDist;

        printf("Origem: %d | aux final: %d | maiorDist: %f | destino: %d\n",
       entradas[i], aux,distancias[i], saidas[i]);
        
    }


}


int achar_maior(int *entrada, float*tempo, int tamanho){
    int maior = 0;
    float maiorTempo = 0.0;
    for(int i=0;i<tamanho;i++){
        if(*(tempo+i)>maiorTempo){
            maior = i;
            maiorTempo = *(tempo+i);
        }
    }

    return maior;
}

