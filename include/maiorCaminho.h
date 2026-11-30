#ifndef MAIORCAMINHO_H
#define MAIORCAMINHO_H

#include "DigrafoLista.h"


int * entradas(Digrafo *g, int *qtd);
void maiorCaminho(Digrafo *g, int *entradas, int *saidas, int qtd, float *distancias);
int achar_maior(int *entrada,float*tempo, int tamanho);

#endif