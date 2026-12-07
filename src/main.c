#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <stdbool.h>
#include "abb.h"
#include "atividade.h"
#include "historico.h"
#include "fila.h"

/* Define os comandos do sistema */
typedef enum {
    CMD_FIM,
    CMD_CRIAR,
    CMD_BUSCAR,
    CMD_LISTAR,
    CMD_ARVORE,
    CMD_RELATORIO,
    CMD_INSCREVER,
    CMD_INSCRITOS,
    CMD_ESPERAR,
    CMD_AUMENTAR,
    CMD_CANCELAR,
    CMD_HISTORICO,
    CMD_INVALIDO
} Comando;


/* Converte uma string válida em inteiro positivo */
static bool lerIntValido(const char* string, int* destino) {

    if (string == NULL || *string == '\0') {
        return false;
    }

    char* fim;
    errno = 0;

    long valor = strtol(string, &fim, 10);

    if (string == fim || *fim != '\0' ||
        errno == ERANGE || valor < INT_MIN || valor > INT_MAX) {
        return false;
    }

    if (valor <= 0) {
        return false;
    }

    *destino = (int)valor;

    return true;
}


/* Identifica o comando digitado */
static Comando identificarComando(const char* comando) {

    if (strcmp(comando, "FIM") == 0) return CMD_FIM;
    if (strcmp(comando, "CRIAR") == 0) return CMD_CRIAR;
    if (strcmp(comando, "BUSCAR") == 0) return CMD_BUSCAR;
    if (strcmp(comando, "LISTAR") == 0) return CMD_LISTAR;
    if (strcmp(comando, "ARVORE") == 0) return CMD_ARVORE;
    if (strcmp(comando, "RELATORIO") == 0) return CMD_RELATORIO;

    if (strcmp(comando, "INSCREVER") == 0) return CMD_INSCREVER;
    if (strcmp(comando, "INSCRITOS") == 0) return CMD_INSCRITOS;
    if (strcmp(comando, "ESPERA") == 0) return CMD_ESPERAR;
    if (strcmp(comando, "AUMENTAR") == 0) return CMD_AUMENTAR;
    if (strcmp(comando, "CANCELAR") == 0) return CMD_CANCELAR;
    if (strcmp(comando, "HISTORICO") == 0) return CMD_HISTORICO;

    return CMD_INVALIDO;
}


/* Imprime os estudantes inscritos em uma atividade */
static void imprimirInscritos(const Atividade* atividade) {

    // Ponteiro para percorrer a lista de inscritos
    const NoLista* atual = atividade->inscritos.inicio;

    // Imprime o código e a quantidade de inscritos
    printf("INSCRITOS %d %d",
        atividade->codigo, atividade->qtdInscritos);

    // Percorre a lista mostrando as matrículas
    while (atual != NULL) {
        printf(" %d", atual->matricula);
        atual = atual->prox;
    }

    printf("\n");
}


/* Realiza a inscrição de um estudante */
static int inscreverEstudante(Atividade* atividade, Historico* historico,
    int matricula, const char* nome) {

    // Verifica se os dados necessários existem
    if (atividade == NULL || historico == NULL ||
        atividade->espera == NULL || nome == NULL ||
        nome[0] == '\0' || matricula <= 0) {
        return 0;
    }

    // Verifica se o estudante já está inscrito
    if (buscarMatricula(&atividade->inscritos, matricula) != NULL) {
        printf("ERRO ALUNO_DUPLICADO\n");
        return 0;
    }

    // Verifica se o estudante já está na fila de espera
    if (buscarMatriculaFila(atividade->espera, matricula)) {
        printf("ERRO ALUNO_DUPLICADO\n");
        return 0;
    }

    // Verifica se existem vagas disponíveis
    if (atividade->qtdInscritos < atividade->capacidade) {

        // Insere o estudante no final da lista
        if (!inserirFim(&atividade->inscritos, matricula, nome)) {
            return 0;
        }

        atividade->qtdInscritos++;

        // Registra a inscrição no histórico
        if (!registrarEvento(historico, "INSCRICAO",
            atividade->codigo, matricula)) {

            // Desfaz a inscrição caso ocorra uma falha
            removerMatricula(&atividade->inscritos, matricula);
            atividade->qtdInscritos--;

            return 0;
        }

        printf("OK INSCRITO %d %d\n",
            atividade->codigo, matricula);
    }
    else {

        // Adiciona o estudante ao final da fila
        if (!enfileirarFila(atividade->espera, matricula, nome)) {
            return 0;
        }

        atividade->qtdEspera = tamanhoFila(atividade->espera);

        // Registra a entrada na fila de espera
        if (!registrarEvento(historico, "ENTRADA_ESPERA",
            atividade->codigo, matricula)) {

            // Remove o estudante caso o registro falhe
            cancelarReserva(atividade->espera, matricula);
            atividade->qtdEspera = tamanhoFila(atividade->espera);

            return 0;
        }

        printf("OK ESPERA %d %d %d\n",
            atividade->codigo,
            matricula,
            atividade->qtdEspera);
    }

    return 1;
}


/* Cancela a inscrição ou a reserva de um estudante */
static int cancelarEstudante(Atividade* atividade, Historico* historico,
    int matricula) {

    // Verifica se a atividade, o histórico e a fila existem
    if (atividade == NULL || historico == NULL ||
        atividade->espera == NULL) {
        return 0;
    }

    // Procura o estudante na lista de inscritos
    if (buscarMatricula(&atividade->inscritos, matricula) != NULL) {

        int matriculaPromovida;
        char nomePromovido[100];

        // Consulta o primeiro estudante da fila
        bool temPromocao = consultarPrimeiro(
            atividade->espera,
            &matriculaPromovida,
            nomePromovido
        );

        // Registra o cancelamento
        if (!registrarEvento(historico, "CANCEL_INSCRICAO",
            atividade->codigo, matricula)) {
            return 0;
        }

        // Remove o estudante da lista
        if (!removerMatricula(&atividade->inscritos, matricula)) {
            return 0;
        }

        atividade->qtdInscritos--;

        printf("OK CANCELADO_INSCRITO %d %d\n",
            atividade->codigo, matricula);

        // Verifica se existe alguém para ser promovido
        if (temPromocao) {

            // Adiciona o primeiro da fila ao final da lista
            if (!inserirFim(&atividade->inscritos,
                matriculaPromovida, nomePromovido)) {
                return 0;
            }

            // Registra a promoção
            if (!registrarEvento(historico, "PROMOCAO",
                atividade->codigo, matriculaPromovida)) {

                removerMatricula(&atividade->inscritos,
                    matriculaPromovida);

                return 0;
            }

            // Retira o estudante do início da fila
            if (!desenfileirarFila(atividade->espera, NULL, NULL)) {
                removerMatricula(&atividade->inscritos,
                    matriculaPromovida);
                return 0;
            }

            atividade->qtdInscritos++;
            atividade->qtdEspera = tamanhoFila(atividade->espera);

            printf("PROMOVIDO %d %d\n",
                atividade->codigo, matriculaPromovida);
        }

        return 1;
    }

    // Procura o estudante na fila de espera
    if (buscarMatriculaFila(atividade->espera, matricula)) {

        // Registra o cancelamento da espera
        if (!registrarEvento(historico, "CANCEL_ESPERA",
            atividade->codigo, matricula)) {
            return 0;
        }

        // Remove o estudante da fila
        if (!cancelarReserva(atividade->espera, matricula)) {
            return 0;
        }

        atividade->qtdEspera = tamanhoFila(atividade->espera);

        printf("OK CANCELADO_ESPERA %d %d\n",
            atividade->codigo, matricula);

        return 1;
    }

    printf("ERRO ALUNO_NAO_ENCONTRADO\n");

    return 0;
}


/* Processa o comando FIM */
static bool processarFim(void) {

    if (strtok(NULL, " \t") != NULL) {
        printf("ERRO PARAMETROS\n");
        return false;
    }

    printf("FIM\n");

    return true;
}


/* Processa o comando CRIAR */
static void processarCriar(ABB* arvore, Historico* historico) {

    int codigo;
    int capacidade;

    char* strCodigo = strtok(NULL, " \t");
    char* strCapacidade = strtok(NULL, " \t");
    char* titulo = strtok(NULL, " \t");
    char* extra = strtok(NULL, " \t");

    if (!lerIntValido(strCodigo, &codigo) ||
        !lerIntValido(strCapacidade, &capacidade) ||
        titulo == NULL || strlen(titulo) >= 100 || extra != NULL) {

        printf("ERRO PARAMETROS\n");
    }
    else if (buscarAtividade(arvore, codigo) != NULL) {

        printf("ERRO ATIVIDADE_EXISTE\n");
    }
    else {

        Atividade* nova = criarAtividade(codigo, titulo, capacidade);

        if (nova == NULL) {
            return;
        }

        if (!inserirAbb(arvore, nova)) {
            destruirAtividade(nova);
            return;
        }

        // Registra o cadastro no histórico
        registrarEvento(historico, "CADASTRO", codigo, 0);

        printf("OK CRIAR %d\n", codigo);
    }
}


/* Processa o comando BUSCAR */
static void processarBuscar(ABB* arvore) {

    int codigo;

    char* strCodigo = strtok(NULL, " \t");
    char* extra = strtok(NULL, " \t");

    if (!lerIntValido(strCodigo, &codigo) || extra != NULL) {
        printf("ERRO PARAMETROS\n");
    }
    else {

        Atividade* atividade = buscarAtividade(arvore, codigo);

        if (atividade == NULL) {
            printf("ERRO ATIVIDADE_INEXISTENTE\n");
        }
        else {
            printf("ATIVIDADE %d %s %d %d %d\n",
                atividade->codigo,
                atividade->titulo,
                atividade->capacidade,
                atividade->qtdInscritos,
                atividade->qtdEspera);
        }
    }
}


/* Processa o comando LISTAR */
static void processarListar(ABB* arvore) {

    if (strtok(NULL, " \t") != NULL) {
        printf("ERRO PARAMETROS\n");
    }
    else {
        calcularPercurso(arvore, true);
    }
}


/* Processa o comando ARVORE */
static void processarArvore(ABB* arvore) {

    if (strtok(NULL, " \t") != NULL) {
        printf("ERRO PARAMETROS\n");
    }
    else {
        printf("ARVORE %d %d\n",
            contarNo(arvore), calcularAltura(arvore));
    }
}


/* Processa o comando RELATORIO */
static void processarRelatorio(ABB* arvore) {

    if (strtok(NULL, " \t") != NULL) {
        printf("ERRO PARAMETROS\n");
    }
    else {
        calcularPercurso(arvore, false);
    }
}


/* Processa o comando INSCREVER */
static void processarInscrever(ABB* arvore, Historico* historico) {

    int codigo;
    int matricula;

    char* strCodigo = strtok(NULL, " \t");
    char* strMatricula = strtok(NULL, " \t");
    char* nome = strtok(NULL, " \t");
    char* extra = strtok(NULL, " \t");

    if (!lerIntValido(strCodigo, &codigo) ||
        !lerIntValido(strMatricula, &matricula) ||
        nome == NULL || strlen(nome) >= 100 || extra != NULL) {

        printf("ERRO PARAMETROS\n");
        return;
    }

    // Verifica se a atividade existe
    Atividade* atividade = buscarAtividade(arvore, codigo);

    if (atividade == NULL) {
        printf("ERRO ATIVIDADE_INEXISTENTE\n");
        return;
    }

    // Realiza a inscrição
    inscreverEstudante(atividade, historico, matricula, nome);
}


/* Processa o comando INSCRITOS */
static void processarInscritos(ABB* arvore) {

    int codigo;

    char* strCodigo = strtok(NULL, " \t");
    char* extra = strtok(NULL, " \t");

    if (!lerIntValido(strCodigo, &codigo) || extra != NULL) {
        printf("ERRO PARAMETROS\n");
        return;
    }

    Atividade* atividade = buscarAtividade(arvore, codigo);

    if (atividade == NULL) {
        printf("ERRO ATIVIDADE_INEXISTENTE\n");
        return;
    }

    imprimirInscritos(atividade);
}

/* Processa o comando ESPERAR */
static void processarEsperar(ABB* arvore) {

    int codigo;

    char* strCodigo = strtok(NULL, " \t");
    char* extra = strtok(NULL, " \t");

    if (!lerIntValido(strCodigo, &codigo) || extra != NULL) {
        printf("ERRO PARAMETROS\n");
        return;
    }

    Atividade* atividade = buscarAtividade(arvore, codigo);

    if (atividade == NULL) {
        printf("ERRO ATIVIDADE_INEXISTENTE\n");
        return;
    }

    imprimirFila(atividade->espera, codigo);
}

/* Processa o comando AUMENTAR */
static void processarAumentar(ABB* arvore, Historico* historico) {

    int codigo;
    int d;

    char* strCodigo = strtok(NULL, " \t");
    char* strD = strtok(NULL, " \t");
    char* extra = strtok(NULL, " \t");

    if (!lerIntValido(strCodigo, &codigo) ||
        !lerIntValido(strD, &d) ||
        extra != NULL) {

        printf("ERRO PARAMETROS\n");
        return;
    }

    Atividade* atividade = buscarAtividade(arvore, codigo);

    if (atividade == NULL) {
        printf("ERRO ATIVIDADE_INEXISTENTE\n");
        return;
    }

    int* matriculas = malloc((size_t)d * sizeof(int));

    if (matriculas == NULL) {
        return;
    }

    int k = aumentarCapacidade(atividade, historico, d, matriculas);

    if (k < 0) {
        free(matriculas);
        return;
    }

    printf("OK AUMENTAR %d %d %d\n",
        atividade->codigo, atividade->capacidade, k);

    for (int i = 0; i < k; i++) {
        printf("PROMOVIDO %d %d\n", atividade->codigo, matriculas[i]);
    }

    free(matriculas);
}

/* Processa o comando CANCELAR */
static void processarCancelar(ABB* arvore, Historico* historico) {

    int codigo;
    int matricula;

    char* strCodigo = strtok(NULL, " \t");
    char* strMatricula = strtok(NULL, " \t");
    char* extra = strtok(NULL, " \t");

    if (!lerIntValido(strCodigo, &codigo) ||
        !lerIntValido(strMatricula, &matricula) ||
        extra != NULL) {

        printf("ERRO PARAMETROS\n");
        return;
    }

    Atividade* atividade = buscarAtividade(arvore, codigo);

    if (atividade == NULL) {
        printf("ERRO ATIVIDADE_INEXISTENTE\n");
        return;
    }

    cancelarEstudante(atividade, historico, matricula);
}


/* Processa o comando HISTORICO */
static void processarHistorico(Historico* historico) {

    if (strtok(NULL, " \t") != NULL) {
        printf("ERRO PARAMETROS\n");
        return;
    }

    imprimirHistorico(historico);
}


/* Função principal */
int main(void) {

    // Cria a árvore de atividades
    ABB* arvore = criarAbb();

    if (arvore == NULL) {
        return 1;
    }

    // Inicializa o histórico
    Historico historico;
    inicializarHistorico(&historico);

    char linha[512];
    bool encerrar = false;

    // Lê os comandos até FIM ou até o fim do arquivo
    while (!encerrar && fgets(linha, sizeof(linha), stdin) != NULL) {

        // Retira a quebra de linha
        linha[strcspn(linha, "\r\n")] = '\0';

        // Separa o comando dos argumentos
        char* comando = strtok(linha, " \t");

        if (comando == NULL) {
            continue;
        }

        switch (identificarComando(comando)) {

        case CMD_FIM:
            encerrar = processarFim();
            break;

        case CMD_CRIAR:
            processarCriar(arvore, &historico);
            break;

        case CMD_BUSCAR:
            processarBuscar(arvore);
            break;

        case CMD_LISTAR:
            processarListar(arvore);
            break;

        case CMD_ARVORE:
            processarArvore(arvore);
            break;

        case CMD_RELATORIO:
            processarRelatorio(arvore);
            break;

        case CMD_INSCREVER:
            processarInscrever(arvore, &historico);
            break;

        case CMD_INSCRITOS:
            processarInscritos(arvore);
            break;

        case CMD_ESPERAR:
            processarEsperar(arvore);
            break;

        case CMD_AUMENTAR:
            processarAumentar(arvore, &historico);
            break;

        case CMD_CANCELAR:
            processarCancelar(arvore, &historico);
            break;

        case CMD_HISTORICO:
            processarHistorico(&historico);
            break;

        default:
            printf("ERRO PARAMETROS\n");
            break;
        }
    }

    // Libera o histórico
    liberarHistorico(&historico);

    // Libera a árvore e suas atividades
    destruirAbb(arvore);

    return 0;
}