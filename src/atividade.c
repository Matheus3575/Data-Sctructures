#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "atividade.h"
#include "historico.h"
#include "fila.h"
#include "lista.h"

Atividade* criarAtividade(const int codigo, const char* titulo, int capacidade) {
    Atividade* novaAtividade = malloc(sizeof(Atividade));
    if (novaAtividade == NULL) {
        return NULL;
    }

    novaAtividade->codigo = codigo;
    novaAtividade->capacidade = capacidade;
    novaAtividade->qtdInscritos = 0;
    novaAtividade->qtdEspera = 0;

    strncpy(novaAtividade->titulo, titulo, sizeof(novaAtividade->titulo) - 1);
    novaAtividade->titulo[sizeof(novaAtividade->titulo) - 1] = '\0';

    inicializarLista(&novaAtividade->inscritos);

    novaAtividade->espera = criarFila();
    if (novaAtividade->espera == NULL) {
        liberarLista(&novaAtividade->inscritos);
        free(novaAtividade);
        return NULL;
    }

    return novaAtividade;
}

//Aumento de capacidade
int aumentarCapacidade(Atividade *atividade, Historico *historico, int d, int *matriculasPromavidas) {
    if (atividade == NULL || historico == NULL || d <= 0 || matriculasPromavidas == NULL) {
        return -1;
    }

    //Atualiza a capacidade
    int novaCapacidade = atividade->capacidade + d;

    //Registra o aumento de capacidade
    if (!registrarEvento(historico, "AUMENTO_CAPACIDADE", atividade->codigo, 0)) {
        return -1;
    }

    atividade->capacidade = novaCapacidade;
    int k = 0;

    //Promove estudantes enquanto houver vagas e estudantes na fila
    while (atividade->qtdInscritos < atividade->capacidade && !filaVazia(atividade->espera)) {
        int matricula;
        char nome[100];

        //Consulta o primeiro estudante
        if (!consultarPrimeiro(atividade->espera, &matricula, nome)) {
            break;
        }

        //Insere na lista de inscritos
        if (!inserirFim(&atividade->inscritos, matricula, nome)) {
            break;
        }

        //Registra a promoção no historico
        if(!registrarEvento(historico, "PROMOCAO", atividade->codigo, matricula)){
            
            //Remove o estudante da lista caso o registro falhe
            removerMatricula(&atividade->inscritos, matricula);
            break;
        }

        //Armazena a matricula promovidas
        matriculasPromavidas[k] = matricula;

        //Remove da fila
        desenfileirarFila(atividade->espera, NULL, NULL);

        //Atualiza quantidades
        atividade->qtdInscritos++;
        atividade->qtdEspera--;

        k++;
    }

    return k;
}

void destruirAtividade(Atividade* atividade) {
    if (atividade == NULL) {
        return;
    }

    // Libera os estudantes da lista de inscritos
    liberarLista(&atividade->inscritos);

    // Libera a fila de espera
    destruirFila(atividade->espera);

    // Libera a memória da atividade
    free(atividade);
}