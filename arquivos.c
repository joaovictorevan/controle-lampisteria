#include <stdio.h>
#include <stdlib.h>
#include "arquivos.h"

int salvar_equipamentos(const char *arquivo, NoEquipamento *inicio) {
    FILE *fp = fopen(arquivo, "wb");
    NoEquipamento *atual;
    int quantidade = contar_equipamentos(inicio);

    if (fp == NULL) {
        return -1;
    }
    if (fwrite(&quantidade, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return -1;
    }
    for (atual = inicio; atual != NULL; atual = atual->prox) {
        if (fwrite(&atual->dados, sizeof(Equipamento), 1, fp) != 1) {
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    return quantidade;
}

int carregar_equipamentos(const char *arquivo, NoEquipamento **inicio) {
    FILE *fp = fopen(arquivo, "rb");
    NoEquipamento *lista = NULL;
    Equipamento lido;
    int quantidade, i;

    if (fp == NULL) {
        return -1;
    }
    if (fread(&quantidade, sizeof(int), 1, fp) != 1 || quantidade < 0) {
        fclose(fp);
        return -1;
    }

    /* inserir_equipamento recria cada nó e já o religa na posição certa da lista ordenada. */
    for (i = 0; i < quantidade; i++) {
        if (fread(&lido, sizeof(Equipamento), 1, fp) != 1 ||
            inserir_equipamento(&lista, lido) != EQUIP_OK) {
            liberar_equipamentos(&lista);
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    *inicio = lista;
    return quantidade;
}

int salvar_historico(const char *arquivo, const Historico *historico) {
    FILE *fp = fopen(arquivo, "wb");
    NoMovimentacao *atual;

    if (fp == NULL) {
        return -1;
    }
    if (fwrite(&historico->total, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return -1;
    }
    for (atual = historico->inicio; atual != NULL; atual = atual->prox) {
        if (fwrite(&atual->dados, sizeof(Movimentacao), 1, fp) != 1) {
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    return historico->total;
}

int carregar_historico(const char *arquivo, Historico *historico) {
    FILE *fp = fopen(arquivo, "rb");
    Movimentacao lida;
    int quantidade, i;

    inicializar_historico(historico);
    if (fp == NULL) {
        return -1;
    }
    if (fread(&quantidade, sizeof(int), 1, fp) != 1 || quantidade < 0) {
        fclose(fp);
        return -1;
    }

    for (i = 0; i < quantidade; i++) {
        if (fread(&lida, sizeof(Movimentacao), 1, fp) != 1 ||
            !anexar_movimentacao(historico, lida)) {
            liberar_historico(historico);
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    return quantidade;
}

int salvar_fila(const char *arquivo, const Fila *fila) {
    FILE *fp = fopen(arquivo, "wb");
    NoSolicitacao *atual;

    if (fp == NULL) {
        return -1;
    }
    if (fwrite(&fila->proximo_protocolo, sizeof(int), 1, fp) != 1 ||
        fwrite(&fila->tamanho, sizeof(int), 1, fp) != 1) {
        fclose(fp);
        return -1;
    }
    for (atual = fila->inicio; atual != NULL; atual = atual->prox) {
        if (fwrite(&atual->dados, sizeof(Solicitacao), 1, fp) != 1) {
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    return fila->tamanho;
}

int carregar_fila(const char *arquivo, Fila *fila) {
    FILE *fp = fopen(arquivo, "rb");
    Solicitacao lida;
    int proximo, quantidade, i;

    inicializar_fila(fila);
    if (fp == NULL) {
        return -1;
    }
    if (fread(&proximo, sizeof(int), 1, fp) != 1 || fread(&quantidade, sizeof(int), 1, fp) != 1 ||
        proximo < 1 || quantidade < 0) {
        fclose(fp);
        return -1;
    }

    for (i = 0; i < quantidade; i++) {
        if (fread(&lida, sizeof(Solicitacao), 1, fp) != 1 || !enfileirar(fila, lida)) {
            liberar_fila(fila);
            fclose(fp);
            return -1;
        }
    }
    fila->proximo_protocolo = proximo;

    fclose(fp);
    return quantidade;
}

/* Grava da base para o topo, para que ao carregar basta empilhar na ordem lida. */
static int gravar_da_base(FILE *fp, const NoOperacao *no) {
    if (no == NULL) {
        return 1;
    }
    if (!gravar_da_base(fp, no->prox)) {
        return 0;
    }
    return fwrite(&no->dados, sizeof(Operacao), 1, fp) == 1;
}

int salvar_operacoes(const char *arquivo, const Pilha *pilha) {
    FILE *fp = fopen(arquivo, "wb");

    if (fp == NULL) {
        return -1;
    }
    if (fwrite(&pilha->total, sizeof(int), 1, fp) != 1 || !gravar_da_base(fp, pilha->topo)) {
        fclose(fp);
        return -1;
    }

    fclose(fp);
    return pilha->total;
}

int carregar_operacoes(const char *arquivo, Pilha *pilha) {
    FILE *fp = fopen(arquivo, "rb");
    Operacao lida;
    int quantidade, i;

    inicializar_pilha(pilha);
    if (fp == NULL) {
        return -1;
    }
    if (fread(&quantidade, sizeof(int), 1, fp) != 1 || quantidade < 0) {
        fclose(fp);
        return -1;
    }

    for (i = 0; i < quantidade; i++) {
        if (fread(&lida, sizeof(Operacao), 1, fp) != 1 || !empilhar_registro(pilha, lida)) {
            liberar_pilha(pilha);
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    return quantidade;
}
