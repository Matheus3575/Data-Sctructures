#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fila.h"

//Inicializar a fila
Fila *criarFila(void){
    Fila *fila = (Fila *)malloc(sizeof(Fila));
    
    if(fila == NULL){
        return NULL;
    }

    fila->inicio = NULL;
    fila->fim = NULL;
    fila->tamanho = 0;
    return fila;
}

//Verifica se a fila está vazia
bool filaVazia(const Fila *fila){
    return (fila == NULL || fila->inicio == NULL);
}

//Retorna a quantidade de elementos na fila
int tamanhoFila(const Fila *fila){
    if(fila == NULL){
        return 0;
    }

    return fila->tamanho;
}

//Verifica se uma matrícula já está na fila
bool buscarMatriculaFila(const Fila *fila, int matricula){
    if(filaVazia(fila)){
        return false;
    }

    NoFila *atual = fila->inicio;
    while(atual != NULL){
        if(atual->matricula == matricula){
            return true;
        }
        atual = atual->prox;
    }

    return false;
}

//Adiciona os elementos na fila
bool enfileirarFila(Fila *fila, int matricula, const char *nome){
    if(fila == NULL || nome == NULL){
        return false;
    }

    NoFila *novo = (NoFila *)malloc(sizeof(NoFila));
    if(novo == NULL){
        return false;
    }

    novo->matricula = matricula;
    snprintf(novo->nome, sizeof(novo->nome), "%s", nome);
    novo->prox = NULL;

    if(fila->fim == NULL){
        fila->inicio = novo;
        fila->fim = novo;
    } else{
        fila->fim->prox = novo;
        fila->fim = novo;
    }

    fila->tamanho++;
    return true;
}

//Remove os elementos da fila
bool desenfileirarFila(Fila *fila, int *matriculaRemovida, char *nomeRemovido){
    if(filaVazia(fila)){
        return false;
    }

    NoFila *temp = fila->inicio;

    if(matriculaRemovida != NULL){
        *matriculaRemovida = temp->matricula;
    }

    if(nomeRemovido != NULL){
        strcpy(nomeRemovido, temp->nome);
    }
    
    fila->inicio = temp->prox;

    if(fila->inicio == NULL){
        fila->fim = NULL;
    }

    free(temp);
    fila->tamanho--;
    return true;
}

//Consulta o elemento da fila, sem removê-lo
bool consultarPrimeiro(const Fila *fila, int *matricula, char *nome){
    if(filaVazia(fila)){
        return false;
    }

    if(matricula != NULL){
        *matricula = fila->inicio->matricula;
    }

    if(nome != NULL){
        strcpy(nome, fila->inicio->nome);
    }

    return true;
}

//Cancela um elemento a partir da matrícula
bool cancelarReserva(Fila *fila, int matricula){
    if(filaVazia(fila)){
        return false;
    }

    NoFila *atual = fila->inicio;
    NoFila *anterior = NULL;

    while(atual != NULL){
        if(atual->matricula == matricula){

            if(anterior == NULL){
                fila->inicio = atual->prox;
            } else{
                anterior->prox = atual->prox;
            }

            if(atual == fila->fim){
                fila->fim = anterior;
            }

            free(atual);
            fila->tamanho--;

            return true;
        }

        anterior = atual;
        atual = atual->prox;
    }
    
    return false;
}

//Mostra os estudantes da fila na ordem FIFO
void imprimirFila(const Fila *fila, int codigoAtividade) {
    if (fila == NULL || filaVazia(fila)) {
        printf("ESPERA %d 0\n", codigoAtividade);
        return;
    }

    NoFila *atual = fila->inicio;

    printf("ESPERA %d %d", codigoAtividade, fila->tamanho);

    while (atual != NULL) {
        printf(" %d", atual->matricula);
        atual = atual->prox;
    }
    printf("\n");
}

//Libera a memória da fila
void destruirFila(Fila *fila){
    if(fila == NULL){
        return;
    }

    NoFila *atual = fila->inicio;
    while(atual != NULL){
        NoFila *prox = atual->prox;
        free(atual);
        atual = prox;
    }

    free(fila);
}