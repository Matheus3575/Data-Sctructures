#ifndef FILA_H
#define FILA_H

#include <stdbool.h>

//Estrutura do Nó
typedef struct NoFila{
    int matricula;
    char nome[100];
    struct NoFila *prox;
} NoFila;

//Estrutura da fila com início e fim
typedef struct Fila{
    NoFila *inicio;
    NoFila *fim;
    int tamanho;
} Fila;

//Funções da fila

Fila *criarFila(void);

bool filaVazia(const Fila *fila);

int tamanhoFila(const Fila *fila);

bool buscarMatriculaFila(const Fila *fila, int matricula);

bool enfileirarFila(Fila *fila, int matricula, const char *nome);

bool desenfileirarFila(Fila *fila, int *matriculaRemovida, char *nomeRemovido);

bool consultarPrimeiro(const Fila *fila, int *matricula, char *nome);

bool cancelarReserva(Fila *fila, int matricula);

void imprimirFila(const Fila *fila, int codigoAtividade);

void destruirFila(Fila *fila);

#endif