#ifndef EQUIPAMENTOS_H
#define EQUIPAMENTOS_H

#include "entrada.h"

#define EQUIP_OK 1
#define EQUIP_REPETIDO 0
#define EQUIP_SEM_MEMORIA -1

typedef enum {
    DISPONIVEL,
    EMPRESTADO,
    MANUTENCAO
} EstadoEquipamento;

typedef struct {
    char nome[TAM_NOME];
    char matricula[TAM_MATRICULA];
    int protocolo;
} Responsavel;

/* Só dados: é esta struct que vai para o arquivo binário, sem ponteiros. */
typedef struct {
    int id;
    char descricao[TAM_DESCRICAO];
    char categoria[TAM_CATEGORIA];
    char patrimonio[TAM_PATRIMONIO];
    EstadoEquipamento estado;
    Responsavel responsavel;
} Equipamento;

typedef struct NoEquipamento {
    Equipamento dados;
    struct NoEquipamento *prox;
} NoEquipamento;

int inserir_equipamento(NoEquipamento **inicio, Equipamento dados);
NoEquipamento *buscar_equipamento(NoEquipamento *inicio, int id);
NoEquipamento *buscar_disponivel(NoEquipamento *inicio, const char *categoria);
int possui_emprestimo(NoEquipamento *inicio, const char *matricula, const char *categoria);

void emprestar_equipamento(NoEquipamento *no, const char *nome, const char *matricula, int protocolo);
void devolver_equipamento(NoEquipamento *no);

const char *nome_estado(EstadoEquipamento estado);
void imprimir_cabecalho_equipamentos(void);
void imprimir_equipamento(const Equipamento *equipamento);
void listar_equipamentos(NoEquipamento *inicio);
int listar_por_categoria(NoEquipamento *inicio, const char *categoria);
int contar_equipamentos(NoEquipamento *inicio);

void liberar_equipamentos(NoEquipamento **inicio);

#endif
