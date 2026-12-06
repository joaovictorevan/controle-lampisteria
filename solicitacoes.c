#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "solicitacoes.h"

void inicializar_fila(Fila *fila) {
    fila->inicio = NULL;
    fila->fim = NULL;
    fila->tamanho = 0;
    fila->proximo_protocolo = 1;
}

int fila_vazia(const Fila *fila) {
    return fila->inicio == NULL;
}

static NoSolicitacao *criar_no(Solicitacao dados) {
    NoSolicitacao *novo = (NoSolicitacao *) malloc(sizeof(NoSolicitacao));

    if (novo != NULL) {
        novo->dados = dados;
        novo->prox = NULL;
    }
    return novo;
}

int enfileirar(Fila *fila, Solicitacao dados) {
    NoSolicitacao *novo = criar_no(dados);

    if (novo == NULL) {
        return 0;
    }

    if (fila_vazia(fila)) {
        fila->inicio = novo;
    } else {
        fila->fim->prox = novo;
    }
    fila->fim = novo;
    fila->tamanho++;
    return 1;
}

/* Usado só para devolver ao início uma solicitação que não pôde ser atendida. */
int enfileirar_inicio(Fila *fila, Solicitacao dados) {
    NoSolicitacao *novo = criar_no(dados);

    if (novo == NULL) {
        return 0;
    }

    novo->prox = fila->inicio;
    fila->inicio = novo;
    if (fila->fim == NULL) {
        fila->fim = novo;
    }
    fila->tamanho++;
    return 1;
}

int desenfileirar(Fila *fila, Solicitacao *removida) {
    NoSolicitacao *primeiro;

    if (fila_vazia(fila)) {
        return 0;
    }

    primeiro = fila->inicio;
    *removida = primeiro->dados;
    fila->inicio = primeiro->prox;
    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }
    free(primeiro);
    fila->tamanho--;
    return 1;
}

/* Remove do meio da fila religando o anterior ao seguinte, sem mexer na ordem dos demais. */
int cancelar_solicitacao(Fila *fila, int protocolo, Solicitacao *cancelada) {
    NoSolicitacao *anterior = NULL, *atual = fila->inicio;

    while (atual != NULL && atual->dados.protocolo != protocolo) {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual == NULL) {
        return 0;
    }

    if (anterior == NULL) {
        fila->inicio = atual->prox;
    } else {
        anterior->prox = atual->prox;
    }
    if (atual == fila->fim) {
        fila->fim = anterior;
    }

    *cancelada = atual->dados;
    free(atual);
    fila->tamanho--;
    return 1;
}

int existe_pendente(const Fila *fila, const char *matricula, const char *categoria) {
    NoSolicitacao *atual;

    for (atual = fila->inicio; atual != NULL; atual = atual->prox) {
        if (strcmp(atual->dados.matricula, matricula) == 0 &&
            textos_iguais(atual->dados.categoria, categoria)) {
            return 1;
        }
    }
    return 0;
}

void listar_solicitacoes(const Fila *fila) {
    NoSolicitacao *atual;
    char solicitante[TAM_NOME + TAM_MATRICULA + 4];
    int posicao = 1;

    if (fila_vazia(fila)) {
        printf("Fila de solicitacoes vazia.\n");
        return;
    }

    printf("Fila de solicitacoes (%d):\n", fila->tamanho);
    for (atual = fila->inicio; atual != NULL; atual = atual->prox) {
        snprintf(solicitante, sizeof(solicitante), "%s (%s)", atual->dados.nome, atual->dados.matricula);
        printf("%do | Protocolo %d | %-24s | %-16s | %-22s | %s\n",
               posicao, atual->dados.protocolo, solicitante,
               atual->dados.categoria, atual->dados.local, atual->dados.data);
        posicao++;
    }
}

/* Mantém o contador de protocolos: protocolo nunca se repete na mesma sessão. */
void liberar_fila(Fila *fila) {
    Solicitacao descartada;

    while (desenfileirar(fila, &descartada)) {
    }
}
