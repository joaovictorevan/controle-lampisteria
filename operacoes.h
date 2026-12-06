#ifndef OPERACOES_H
#define OPERACOES_H

#include "entrada.h"

#define TAM_TEXTO_OPERACAO 200

typedef enum {
    OP_CADASTRO,
    OP_SOLICITACAO,
    OP_EMPRESTIMO,
    OP_RECOLOCACAO,
    OP_DEVOLUCAO,
    OP_MANUTENCAO,
    OP_CANCELAMENTO
} TipoOperacao;

typedef struct {
    int numero;
    TipoOperacao tipo;
    char descricao[TAM_TEXTO_OPERACAO];
    char data[TAM_DATA];
    int id_equipamento; /* 0 quando não se aplica */
    int protocolo;      /* 0 quando não se aplica */
} Operacao;

typedef struct NoOperacao {
    Operacao dados;
    struct NoOperacao *prox;
} NoOperacao;

typedef struct {
    NoOperacao *topo;
    int total;
} Pilha;

void inicializar_pilha(Pilha *pilha);
int empilhar_operacao(Pilha *pilha, TipoOperacao tipo, const char *descricao, int id_equipamento, int protocolo);
int empilhar_registro(Pilha *pilha, Operacao dados);
void listar_operacoes(const Pilha *pilha);
void liberar_pilha(Pilha *pilha);

#endif
