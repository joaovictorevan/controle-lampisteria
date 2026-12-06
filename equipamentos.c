#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "equipamentos.h"

/* Percorre até o primeiro id maior ou igual para manter a lista em ordem crescente. */
int inserir_equipamento(NoEquipamento **inicio, Equipamento dados) {
    NoEquipamento *anterior = NULL, *atual = *inicio, *novo;

    while (atual != NULL && atual->dados.id < dados.id) {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual != NULL && atual->dados.id == dados.id) {
        return EQUIP_REPETIDO;
    }

    novo = (NoEquipamento *) malloc(sizeof(NoEquipamento));
    if (novo == NULL) {
        return EQUIP_SEM_MEMORIA;
    }
    novo->dados = dados;
    novo->prox = atual;

    if (anterior == NULL) {
        *inicio = novo;
    } else {
        anterior->prox = novo;
    }
    return EQUIP_OK;
}

NoEquipamento *buscar_equipamento(NoEquipamento *inicio, int id) {
    NoEquipamento *atual = inicio;

    /* Como a lista é ordenada, dá para parar assim que passar do id procurado. */
    while (atual != NULL && atual->dados.id <= id) {
        if (atual->dados.id == id) {
            return atual;
        }
        atual = atual->prox;
    }
    return NULL;
}

NoEquipamento *buscar_disponivel(NoEquipamento *inicio, const char *categoria) {
    NoEquipamento *atual;

    for (atual = inicio; atual != NULL; atual = atual->prox) {
        if (atual->dados.estado == DISPONIVEL && textos_iguais(atual->dados.categoria, categoria)) {
            return atual;
        }
    }
    return NULL;
}

int possui_emprestimo(NoEquipamento *inicio, const char *matricula, const char *categoria) {
    NoEquipamento *atual;

    for (atual = inicio; atual != NULL; atual = atual->prox) {
        if (atual->dados.estado == EMPRESTADO &&
            strcmp(atual->dados.responsavel.matricula, matricula) == 0 &&
            textos_iguais(atual->dados.categoria, categoria)) {
            return 1;
        }
    }
    return 0;
}

void emprestar_equipamento(NoEquipamento *no, const char *nome, const char *matricula, int protocolo) {
    no->dados.estado = EMPRESTADO;
    strcpy(no->dados.responsavel.nome, nome);
    strcpy(no->dados.responsavel.matricula, matricula);
    no->dados.responsavel.protocolo = protocolo;
}

void devolver_equipamento(NoEquipamento *no) {
    no->dados.estado = DISPONIVEL;
    no->dados.responsavel.nome[0] = '\0';
    no->dados.responsavel.matricula[0] = '\0';
    no->dados.responsavel.protocolo = 0;
}

const char *nome_estado(EstadoEquipamento estado) {
    switch (estado) {
        case DISPONIVEL:
            return "Disponivel";
        case EMPRESTADO:
            return "Emprestado";
        case MANUTENCAO:
            return "Manutencao";
    }
    return "?";
}

void imprimir_cabecalho_equipamentos(void) {
    printf("%-5s %-26s %-16s %-11s %-11s %s\n",
           "ID", "Descricao", "Categoria", "Patrimonio", "Estado", "Responsavel");
}

void imprimir_equipamento(const Equipamento *equipamento) {
    printf("%-5d %-26s %-16s %-11s %-11s ",
           equipamento->id, equipamento->descricao, equipamento->categoria,
           equipamento->patrimonio, nome_estado(equipamento->estado));

    if (equipamento->estado == EMPRESTADO) {
        printf("%s (%s)\n", equipamento->responsavel.nome, equipamento->responsavel.matricula);
    } else {
        printf("-\n");
    }
}

void listar_equipamentos(NoEquipamento *inicio) {
    NoEquipamento *atual;

    if (inicio == NULL) {
        printf("Nenhum equipamento cadastrado.\n");
        return;
    }

    imprimir_cabecalho_equipamentos();
    for (atual = inicio; atual != NULL; atual = atual->prox) {
        imprimir_equipamento(&atual->dados);
    }
}

int listar_por_categoria(NoEquipamento *inicio, const char *categoria) {
    NoEquipamento *atual;
    int encontrados = 0;

    for (atual = inicio; atual != NULL; atual = atual->prox) {
        if (textos_iguais(atual->dados.categoria, categoria)) {
            if (encontrados == 0) {
                imprimir_cabecalho_equipamentos();
            }
            imprimir_equipamento(&atual->dados);
            encontrados++;
        }
    }
    return encontrados;
}

int contar_equipamentos(NoEquipamento *inicio) {
    int total = 0;

    while (inicio != NULL) {
        total++;
        inicio = inicio->prox;
    }
    return total;
}

void liberar_equipamentos(NoEquipamento **inicio) {
    NoEquipamento *atual = *inicio, *proximo;

    while (atual != NULL) {
        proximo = atual->prox;
        free(atual);
        atual = proximo;
    }
    *inicio = NULL;
}
