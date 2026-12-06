#ifndef LAMPISTERIA_H
#define LAMPISTERIA_H

#include "equipamentos.h"
#include "solicitacoes.h"
#include "operacoes.h"
#include "historico.h"

/* Reúne as quatro estruturas para o menu passar um único ponteiro às operações. */
typedef struct {
    NoEquipamento *equipamentos;
    Fila fila;
    Pilha operacoes;
    Historico historico;
} Sistema;

void iniciar_sistema(Sistema *sistema);

void cadastrar_equipamento(Sistema *sistema);
void mostrar_equipamentos(const Sistema *sistema);
void buscar_equipamentos(const Sistema *sistema);
void registrar_solicitacao(Sistema *sistema);
void mostrar_solicitacoes(const Sistema *sistema);
void atender_solicitacao(Sistema *sistema);
void registrar_devolucao(Sistema *sistema);
void alterar_manutencao(Sistema *sistema);
void cancelar_pedido(Sistema *sistema);
void mostrar_estado(const Sistema *sistema);
void salvar_sistema(const Sistema *sistema);
void carregar_sistema(Sistema *sistema);

void liberar_sistema(Sistema *sistema);
void encerrar_sistema(Sistema *sistema);

#endif
