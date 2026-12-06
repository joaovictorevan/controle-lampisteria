#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include "equipamentos.h"
#include "solicitacoes.h"
#include "operacoes.h"
#include "historico.h"

#define ARQ_EQUIPAMENTOS "equipamentos.bin"
#define ARQ_HISTORICO "historico.bin"
#define ARQ_FILA "fila.bin"
#define ARQ_OPERACOES "operacoes.bin"

/*
 * Formato de cada arquivo: um int com a quantidade de registros, seguido dos registros
 * (só a parte de dados de cada nó, nunca os ponteiros). A fila grava antes o contador
 * de protocolos.
 *
 * Salvar retorna a quantidade gravada; carregar retorna a quantidade lida e entrega a
 * estrutura montada no parâmetro de saída. Ambos retornam -1 em caso de erro.
 */
int salvar_equipamentos(const char *arquivo, NoEquipamento *inicio);
int carregar_equipamentos(const char *arquivo, NoEquipamento **inicio);

int salvar_historico(const char *arquivo, const Historico *historico);
int carregar_historico(const char *arquivo, Historico *historico);

int salvar_fila(const char *arquivo, const Fila *fila);
int carregar_fila(const char *arquivo, Fila *fila);

int salvar_operacoes(const char *arquivo, const Pilha *pilha);
int carregar_operacoes(const char *arquivo, Pilha *pilha);

#endif
