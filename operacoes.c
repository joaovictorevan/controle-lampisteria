#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "operacoes.h"

void inicializar_pilha(Pilha *pilha) {
    pilha->topo = NULL;
    pilha->total = 0;
}

/* Empilha um registro já pronto (usado também ao carregar do arquivo). */
int empilhar_registro(Pilha *pilha, Operacao dados) {
    NoOperacao *novo = (NoOperacao *) malloc(sizeof(NoOperacao));

    if (novo == NULL) {
        return 0;
    }
    novo->dados = dados;
    novo->prox = pilha->topo;
    pilha->topo = novo;
    pilha->total++;
    return 1;
}

int empilhar_operacao(Pilha *pilha, TipoOperacao tipo, const char *descricao, int id_equipamento, int protocolo) {
    Operacao operacao;

    memset(&operacao, 0, sizeof(Operacao));

    operacao.numero = pilha->total + 1;
    operacao.tipo = tipo;
    strncpy(operacao.descricao, descricao, TAM_TEXTO_OPERACAO - 1);
    operacao.descricao[TAM_TEXTO_OPERACAO - 1] = '\0';
    data_atual(operacao.data);
    operacao.id_equipamento = id_equipamento;
    operacao.protocolo = protocolo;

    return empilhar_registro(pilha, operacao);
}

void listar_operacoes(const Pilha *pilha) {
    NoOperacao *atual;

    if (pilha->topo == NULL) {
        printf("Nenhuma operacao registrada.\n");
        return;
    }

    for (atual = pilha->topo; atual != NULL; atual = atual->prox) {
        printf("%2d. [%s] %s\n", atual->dados.numero, atual->dados.data, atual->dados.descricao);
    }
}

void liberar_pilha(Pilha *pilha) {
    NoOperacao *atual = pilha->topo, *proximo;

    while (atual != NULL) {
        proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
    inicializar_pilha(pilha);
}
