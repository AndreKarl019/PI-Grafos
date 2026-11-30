#ifndef MATRIZ_H
#define MATRIZ_H

#include "DigrafoLista.h"

typedef struct GrafoMatriz{
    int tamanho;
    int **aresta;
}GrafoMatriz;

GrafoMatriz * listaParaMatriz(Digrafo *g);
void liberaMatriz(GrafoMatriz *g);

#endif