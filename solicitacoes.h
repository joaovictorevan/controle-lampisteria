#ifndef SOLICITACOES_H
#define SOLICITACOES_H

#include "entrada.h"

typedef struct {
    int protocolo;
    char nome[TAM_NOME];
    char matricula[TAM_MATRICULA];
    char categoria[TAM_CATEGORIA];
    char local[TAM_LOCAL];
    char data[TAM_DATA];
} Solicitacao;

typedef struct NoSolicitacao {
    Solicitacao dados;
    struct NoSolicitacao *prox;
} NoSolicitacao;

typedef struct {
    NoSolicitacao *inicio;
    NoSolicitacao *fim;
    int tamanho;
    int proximo_protocolo;
} Fila;

void inicializar_fila(Fila *fila);
int fila_vazia(const Fila *fila);
int enfileirar(Fila *fila, Solicitacao dados);
int enfileirar_inicio(Fila *fila, Solicitacao dados);
int desenfileirar(Fila *fila, Solicitacao *removida);
int cancelar_solicitacao(Fila *fila, int protocolo, Solicitacao *cancelada);
int existe_pendente(const Fila *fila, const char *matricula, const char *categoria);
void listar_solicitacoes(const Fila *fila);
void liberar_fila(Fila *fila);

#endif
