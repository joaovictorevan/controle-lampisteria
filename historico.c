#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "historico.h"

void inicializar_historico(Historico *historico) {
    historico->inicio = NULL;
    historico->fim = NULL;
    historico->total = 0;
}

/* Insere no fim, preservando a ordem cronológica (usado também ao carregar do arquivo). */
int anexar_movimentacao(Historico *historico, Movimentacao dados) {
    NoMovimentacao *novo = (NoMovimentacao *) malloc(sizeof(NoMovimentacao));

    if (novo == NULL) {
        return 0;
    }
    novo->dados = dados;
    novo->prox = NULL;

    if (historico->inicio == NULL) {
        historico->inicio = novo;
    } else {
        historico->fim->prox = novo;
    }
    historico->fim = novo;
    historico->total++;
    return 1;
}

int registrar_movimentacao(Historico *historico, TipoMovimentacao tipo, int id_equipamento,
                           int protocolo, const char *nome, const char *matricula) {
    Movimentacao mov;

    memset(&mov, 0, sizeof(Movimentacao));

    mov.numero = historico->total + 1;
    mov.tipo = tipo;
    mov.id_equipamento = id_equipamento;
    mov.protocolo = protocolo;
    strncpy(mov.nome, nome, TAM_NOME - 1);
    mov.nome[TAM_NOME - 1] = '\0';
    strncpy(mov.matricula, matricula, TAM_MATRICULA - 1);
    mov.matricula[TAM_MATRICULA - 1] = '\0';
    data_atual(mov.data);

    return anexar_movimentacao(historico, mov);
}

static void imprimir_movimentacao(const Movimentacao *mov) {
    char alvo[32];
    char pessoa[TAM_NOME + TAM_MATRICULA + 4];

    if (mov->tipo == MOV_CANCELAMENTO) {
        snprintf(alvo, sizeof(alvo), "protocolo %d", mov->protocolo);
    } else {
        snprintf(alvo, sizeof(alvo), "equipamento %d", mov->id_equipamento);
    }
    snprintf(pessoa, sizeof(pessoa), "%s (%s)", mov->nome, mov->matricula);

    printf("%d. [%s] ", mov->numero, mov->data);
    switch (mov->tipo) {
        case MOV_EMPRESTIMO:
            printf("%-12s | %-15s | %-24s | protocolo %d\n", "Emprestimo", alvo, pessoa, mov->protocolo);
            break;
        case MOV_DEVOLUCAO:
            printf("%-12s | %-15s | %s\n", "Devolucao", alvo, pessoa);
            break;
        case MOV_ENTRADA_MANUTENCAO:
            printf("%-12s | %-15s | entrada\n", "Manutencao", alvo);
            break;
        case MOV_SAIDA_MANUTENCAO:
            printf("%-12s | %-15s | saida\n", "Manutencao", alvo);
            break;
        case MOV_CANCELAMENTO:
            printf("%-12s | %-15s | %s\n", "Cancelamento", alvo, pessoa);
            break;
    }
}

void listar_historico(const Historico *historico) {
    NoMovimentacao *atual;

    if (historico->inicio == NULL) {
        printf("Nenhuma movimentacao registrada.\n");
        return;
    }

    for (atual = historico->inicio; atual != NULL; atual = atual->prox) {
        imprimir_movimentacao(&atual->dados);
    }
}

void liberar_historico(Historico *historico) {
    NoMovimentacao *atual = historico->inicio, *proximo;

    while (atual != NULL) {
        proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
    inicializar_historico(historico);
}
