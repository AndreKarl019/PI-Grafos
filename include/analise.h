#ifndef ANALISE_H
#define ANALISE_H

#include <time.h>
#include "DigrafoLista.h"

struct timespec iniciar_cronometro();
double finalizar_cronometro(struct timespec inicio);
size_t calcular_memoria_digrafo(Digrafo *g);

#endif