#ifndef ATIVIDADE_H
#define ATIVIDADE_H
#include "lista.h"
#include "fila.h"
#include "historico.h"


typedef struct Atividade{
    int codigo;
    char titulo[100];
    int capacidade;
    int qtdInscritos;
    int qtdEspera;
    Lista inscritos;
    Fila *espera;

} Atividade;

Atividade *criarAtividade(const int codigo, const char* titulo, int capacidade);
int aumentarCapacidade(Atividade *atividade, Historico *historico, int d, int *matriculasPromivadas);
void destruirAtividade(Atividade *atividade);

#endif