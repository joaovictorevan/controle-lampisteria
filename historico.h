#ifndef HISTORICO_H
#define HISTORICO_H

#include "entrada.h"

typedef enum {
    MOV_EMPRESTIMO,
    MOV_DEVOLUCAO,
    MOV_ENTRADA_MANUTENCAO,
    MOV_SAIDA_MANUTENCAO,
    MOV_CANCELAMENTO
} TipoMovimentacao;

typedef struct {
    int numero;
    TipoMovimentacao tipo;
    int id_equipamento; /* 0 no cancelamento */
    int protocolo;      /* 0 na devolução e na manutenção */
    char nome[TAM_NOME];
    char matricula[TAM_MATRICULA];
    char data[TAM_DATA];
} Movimentacao;

typedef struct NoMovimentacao {
    Movimentacao dados;
    struct NoMovimentacao *prox;
} NoMovimentacao;

/* Lista simplesmente encadeada; "fim" só evita percorrer tudo a cada inserção. */
typedef struct {
    NoMovimentacao *inicio;
    NoMovimentacao *fim;
    int total;
} Historico;

void inicializar_historico(Historico *historico);
int registrar_movimentacao(Historico *historico, TipoMovimentacao tipo, int id_equipamento,
                           int protocolo, const char *nome, const char *matricula);
int anexar_movimentacao(Historico *historico, Movimentacao dados);
void listar_historico(const Historico *historico);
void liberar_historico(Historico *historico);

#endif
