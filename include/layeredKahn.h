#ifndef LAYEREDKAHN_H
#define LAYEREDKAHN_H

#include "DigrafoLista.h"

typedef struct {
    int id;
    int camada;
} VerticeCamada;

VerticeCamada *layeredKahn(Digrafo *g);

#endif