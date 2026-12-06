#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "lampisteria.h"
#include "arquivos.h"

#define DESTINO_MANTER 1
#define DESTINO_RECOLOCAR 2
#define DESTINO_CANCELAR 3

void iniciar_sistema(Sistema *sistema) {
    sistema->equipamentos = NULL;
    inicializar_fila(&sistema->fila);
    inicializar_pilha(&sistema->operacoes);
    inicializar_historico(&sistema->historico);
}

static void avisar_falta_memoria(void) {
    printf("Erro: memoria insuficiente, operacao nao realizada.\n");
}

void cadastrar_equipamento(Sistema *sistema) {
    Equipamento novo;
    char descricao[TAM_TEXTO_OPERACAO];
    int resultado;

    memset(&novo, 0, sizeof(Equipamento));
    if (!ler_inteiro("Identificador: ", 1, INT_MAX, &novo.id)) {
        return;
    }
    if (buscar_equipamento(sistema->equipamentos, novo.id) != NULL) {
        printf("Erro: ja existe equipamento com identificador %d.\n", novo.id);
        return;
    }
    if (!ler_texto("Descricao: ", novo.descricao, TAM_DESCRICAO) ||
        !ler_texto("Categoria (ex.: Lanterna, Autorresgatador, Detector de gas, Radio): ",
                   novo.categoria, TAM_CATEGORIA) ||
        !ler_texto("Patrimonio: ", novo.patrimonio, TAM_PATRIMONIO)) {
        return;
    }
    novo.estado = DISPONIVEL;

    resultado = inserir_equipamento(&sistema->equipamentos, novo);
    if (resultado == EQUIP_REPETIDO) {
        printf("Erro: ja existe equipamento com identificador %d.\n", novo.id);
        return;
    }
    if (resultado == EQUIP_SEM_MEMORIA) {
        avisar_falta_memoria();
        return;
    }

    snprintf(descricao, sizeof(descricao), "Cadastro do equipamento %d", novo.id);
    empilhar_operacao(&sistema->operacoes, OP_CADASTRO, descricao, novo.id, 0);
    printf("Equipamento %d cadastrado.\n", novo.id);
}

void mostrar_equipamentos(const Sistema *sistema) {
    listar_equipamentos(sistema->equipamentos);
}

void buscar_equipamentos(const Sistema *sistema) {
    NoEquipamento *encontrado;
    char categoria[TAM_CATEGORIA];
    int tipo, id;

    if (sistema->equipamentos == NULL) {
        printf("Nenhum equipamento cadastrado.\n");
        return;
    }
    if (!ler_inteiro("Buscar por (1) identificador ou (2) categoria: ", 1, 2, &tipo)) {
        return;
    }

    if (tipo == 1) {
        if (!ler_inteiro("Identificador: ", 1, INT_MAX, &id)) {
            return;
        }
        encontrado = buscar_equipamento(sistema->equipamentos, id);
        if (encontrado == NULL) {
            printf("Erro: equipamento %d nao encontrado.\n", id);
            return;
        }
        imprimir_cabecalho_equipamentos();
        imprimir_equipamento(&encontrado->dados);
    } else {
        if (!ler_texto("Categoria: ", categoria, TAM_CATEGORIA)) {
            return;
        }
        if (listar_por_categoria(sistema->equipamentos, categoria) == 0) {
            printf("Nenhum equipamento da categoria %s.\n", categoria);
        }
    }
}

void registrar_solicitacao(Sistema *sistema) {
    Solicitacao nova;
    char descricao[TAM_TEXTO_OPERACAO];

    memset(&nova, 0, sizeof(Solicitacao));
    if (!ler_texto("Nome do solicitante: ", nova.nome, TAM_NOME) ||
        !ler_texto("Matricula: ", nova.matricula, TAM_MATRICULA) ||
        !ler_texto("Categoria solicitada: ", nova.categoria, TAM_CATEGORIA) ||
        !ler_texto("Local de trabalho no turno: ", nova.local, TAM_LOCAL) ||
        !ler_data("Data (dd/mm/aaaa, Enter para hoje): ", nova.data)) {
        return;
    }

    if (possui_emprestimo(sistema->equipamentos, nova.matricula, nova.categoria)) {
        printf("Erro: %s (%s) ja possui um %s emprestado.\n", nova.nome, nova.matricula, nova.categoria);
        return;
    }
    if (existe_pendente(&sistema->fila, nova.matricula, nova.categoria)) {
        printf("Erro: %s (%s) ja tem uma solicitacao de %s na fila.\n",
               nova.nome, nova.matricula, nova.categoria);
        return;
    }

    nova.protocolo = sistema->fila.proximo_protocolo;
    if (!enfileirar(&sistema->fila, nova)) {
        avisar_falta_memoria();
        return;
    }
    sistema->fila.proximo_protocolo++;

    snprintf(descricao, sizeof(descricao), "Solicitacao registrada: protocolo %d (%s)",
             nova.protocolo, nova.nome);
    empilhar_operacao(&sistema->operacoes, OP_SOLICITACAO, descricao, 0, nova.protocolo);
    printf("Solicitacao registrada. Protocolo: %d. Posicao na fila: %d.\n",
           nova.protocolo, sistema->fila.tamanho);
}

void mostrar_solicitacoes(const Sistema *sistema) {
    listar_solicitacoes(&sistema->fila);
}

static void registrar_cancelamento(Sistema *sistema, const Solicitacao *cancelada) {
    char descricao[TAM_TEXTO_OPERACAO];

    snprintf(descricao, sizeof(descricao), "Cancelamento do protocolo %d (%s)",
             cancelada->protocolo, cancelada->nome);
    empilhar_operacao(&sistema->operacoes, OP_CANCELAMENTO, descricao, 0, cancelada->protocolo);
    registrar_movimentacao(&sistema->historico, MOV_CANCELAMENTO, 0, cancelada->protocolo,
                           cancelada->nome, cancelada->matricula);
    printf("Protocolo %d cancelado.\n", cancelada->protocolo);
}

/* Solicitação sem equipamento disponível: o operador decide o destino dela. */
static void tratar_indisponivel(Sistema *sistema, const Solicitacao *pedido) {
    char descricao[TAM_TEXTO_OPERACAO];
    int destino;

    printf("Protocolo %d (%s): nao ha %s disponivel.\n", pedido->protocolo, pedido->nome, pedido->categoria);

    if (!ler_inteiro("(1) manter no inicio  (2) recolocar no final  (3) cancelar : ", 1, 3, &destino)) {
        destino = DESTINO_MANTER;
    }

    switch (destino) {
        case DESTINO_MANTER:
            if (enfileirar_inicio(&sistema->fila, *pedido)) {
                printf("Protocolo %d mantido no inicio da fila.\n", pedido->protocolo);
            } else {
                avisar_falta_memoria();
            }
            break;
        case DESTINO_RECOLOCAR:
            if (enfileirar(&sistema->fila, *pedido)) {
                snprintf(descricao, sizeof(descricao), "Protocolo %d recolocado no final da fila",
                         pedido->protocolo);
                empilhar_operacao(&sistema->operacoes, OP_RECOLOCACAO, descricao, 0, pedido->protocolo);
                printf("Protocolo %d recolocado no final da fila.\n", pedido->protocolo);
            } else {
                avisar_falta_memoria();
            }
            break;
        case DESTINO_CANCELAR:
            registrar_cancelamento(sistema, pedido);
            break;
    }
}

void atender_solicitacao(Sistema *sistema) {
    Solicitacao pedido;
    NoEquipamento *equipamento;
    char descricao[TAM_TEXTO_OPERACAO];

    if (!desenfileirar(&sistema->fila, &pedido)) {
        printf("Erro: fila de solicitacoes vazia.\n");
        return;
    }

    equipamento = buscar_disponivel(sistema->equipamentos, pedido.categoria);
    if (equipamento == NULL) {
        tratar_indisponivel(sistema, &pedido);
        return;
    }

    emprestar_equipamento(equipamento, pedido.nome, pedido.matricula, pedido.protocolo);

    snprintf(descricao, sizeof(descricao), "Emprestimo do equipamento %d a %s (protocolo %d)",
             equipamento->dados.id, pedido.nome, pedido.protocolo);
    empilhar_operacao(&sistema->operacoes, OP_EMPRESTIMO, descricao, equipamento->dados.id, pedido.protocolo);
    registrar_movimentacao(&sistema->historico, MOV_EMPRESTIMO, equipamento->dados.id,
                           pedido.protocolo, pedido.nome, pedido.matricula);

    printf("Protocolo %d (%s): equipamento %d emprestado.\n",
           pedido.protocolo, pedido.nome, equipamento->dados.id);
}

void registrar_devolucao(Sistema *sistema) {
    NoEquipamento *equipamento;
    Responsavel anterior;
    char descricao[TAM_TEXTO_OPERACAO];
    int id;

    if (!ler_inteiro("Identificador do equipamento: ", 1, INT_MAX, &id)) {
        return;
    }

    equipamento = buscar_equipamento(sistema->equipamentos, id);
    if (equipamento == NULL) {
        printf("Erro: equipamento %d nao encontrado.\n", id);
        return;
    }
    if (equipamento->dados.estado != EMPRESTADO) {
        printf("Erro: equipamento %d nao esta emprestado.\n", id);
        return;
    }

    anterior = equipamento->dados.responsavel;
    devolver_equipamento(equipamento);

    snprintf(descricao, sizeof(descricao), "Devolucao do equipamento %d (%s)", id, anterior.nome);
    empilhar_operacao(&sistema->operacoes, OP_DEVOLUCAO, descricao, id, anterior.protocolo);
    registrar_movimentacao(&sistema->historico, MOV_DEVOLUCAO, id, 0, anterior.nome, anterior.matricula);

    printf("Devolucao registrada. Equipamento %d disponivel.\n", id);
}

void alterar_manutencao(Sistema *sistema) {
    NoEquipamento *equipamento;
    char descricao[TAM_TEXTO_OPERACAO];
    int id;

    if (!ler_inteiro("Identificador do equipamento: ", 1, INT_MAX, &id)) {
        return;
    }

    equipamento = buscar_equipamento(sistema->equipamentos, id);
    if (equipamento == NULL) {
        printf("Erro: equipamento %d nao encontrado.\n", id);
        return;
    }

    switch (equipamento->dados.estado) {
        case EMPRESTADO:
            printf("Erro: equipamento %d esta emprestado e nao pode entrar em manutencao.\n", id);
            return;
        case DISPONIVEL:
            equipamento->dados.estado = MANUTENCAO;
            snprintf(descricao, sizeof(descricao), "Equipamento %d enviado para manutencao", id);
            registrar_movimentacao(&sistema->historico, MOV_ENTRADA_MANUTENCAO, id, 0, "", "");
            printf("Equipamento %d enviado para manutencao.\n", id);
            break;
        case MANUTENCAO:
            equipamento->dados.estado = DISPONIVEL;
            snprintf(descricao, sizeof(descricao), "Equipamento %d retornou da manutencao", id);
            registrar_movimentacao(&sistema->historico, MOV_SAIDA_MANUTENCAO, id, 0, "", "");
            printf("Equipamento %d retornou da manutencao e esta disponivel.\n", id);
            break;
    }
    empilhar_operacao(&sistema->operacoes, OP_MANUTENCAO, descricao, id, 0);
}

void cancelar_pedido(Sistema *sistema) {
    Solicitacao cancelada;
    int protocolo;

    if (!ler_inteiro("Protocolo: ", 1, INT_MAX, &protocolo)) {
        return;
    }
    if (!cancelar_solicitacao(&sistema->fila, protocolo, &cancelada)) {
        printf("Erro: protocolo %d nao encontrado na fila%s.\n", protocolo,
               fila_vazia(&sistema->fila) ? " (fila vazia)" : "");
        return;
    }

    registrar_cancelamento(sistema, &cancelada);
}

void mostrar_estado(const Sistema *sistema) {
    printf("=== Equipamentos ===\n");
    listar_equipamentos(sistema->equipamentos);

    printf("\n=== Fila de solicitacoes ===\n");
    listar_solicitacoes(&sistema->fila);

    printf("\n=== Operacoes recentes (topo primeiro) ===\n");
    listar_operacoes(&sistema->operacoes);

    printf("\n=== Historico de movimentacoes ===\n");
    listar_historico(&sistema->historico);
}

void salvar_sistema(const Sistema *sistema) {
    int qtd_equipamentos, qtd_movimentacoes;

    qtd_equipamentos = salvar_equipamentos(ARQ_EQUIPAMENTOS, sistema->equipamentos);
    if (qtd_equipamentos < 0) {
        printf("Erro: falha ao gravar o arquivo %s.\n", ARQ_EQUIPAMENTOS);
        return;
    }
    qtd_movimentacoes = salvar_historico(ARQ_HISTORICO, &sistema->historico);
    if (qtd_movimentacoes < 0) {
        printf("Erro: falha ao gravar o arquivo %s.\n", ARQ_HISTORICO);
        return;
    }
    if (salvar_fila(ARQ_FILA, &sistema->fila) < 0) {
        printf("Aviso: falha ao gravar o arquivo %s.\n", ARQ_FILA);
    }
    if (salvar_operacoes(ARQ_OPERACOES, &sistema->operacoes) < 0) {
        printf("Aviso: falha ao gravar o arquivo %s.\n", ARQ_OPERACOES);
    }

    printf("Dados salvos: %d equipamentos, %d movimentacoes.\n", qtd_equipamentos, qtd_movimentacoes);
}

/* Sem o arquivo da fila, o próximo protocolo continua depois do maior já usado. */
static int calcular_proximo_protocolo(const Sistema *sistema) {
    NoMovimentacao *mov;
    NoEquipamento *equip;
    int maior = 0;

    for (mov = sistema->historico.inicio; mov != NULL; mov = mov->prox) {
        if (mov->dados.protocolo > maior) {
            maior = mov->dados.protocolo;
        }
    }
    for (equip = sistema->equipamentos; equip != NULL; equip = equip->prox) {
        if (equip->dados.responsavel.protocolo > maior) {
            maior = equip->dados.responsavel.protocolo;
        }
    }
    return maior + 1;
}

/*
 * Carrega tudo em estruturas temporárias primeiro. Só depois de equipamentos e histórico
 * lidos com sucesso a memória atual é liberada e substituída, para uma falha de leitura
 * não apagar os dados que já estavam em uso.
 */
void carregar_sistema(Sistema *sistema) {
    NoEquipamento *equipamentos = NULL;
    Historico historico;
    Fila fila;
    Pilha operacoes;
    int qtd_equipamentos, qtd_movimentacoes, qtd_fila, qtd_operacoes;

    qtd_equipamentos = carregar_equipamentos(ARQ_EQUIPAMENTOS, &equipamentos);
    if (qtd_equipamentos < 0) {
        printf("Erro: nao foi possivel abrir ou ler o arquivo %s.\n", ARQ_EQUIPAMENTOS);
        return;
    }
    qtd_movimentacoes = carregar_historico(ARQ_HISTORICO, &historico);
    if (qtd_movimentacoes < 0) {
        printf("Erro: nao foi possivel abrir ou ler o arquivo %s.\n", ARQ_HISTORICO);
        liberar_equipamentos(&equipamentos);
        return;
    }
    qtd_fila = carregar_fila(ARQ_FILA, &fila);
    qtd_operacoes = carregar_operacoes(ARQ_OPERACOES, &operacoes);

    liberar_sistema(sistema);
    sistema->equipamentos = equipamentos;
    sistema->historico = historico;
    sistema->fila = fila;
    sistema->operacoes = operacoes;

    if (qtd_fila < 0) {
        sistema->fila.proximo_protocolo = calcular_proximo_protocolo(sistema);
        printf("Aviso: arquivo %s indisponivel, fila iniciada vazia.\n", ARQ_FILA);
    }
    if (qtd_operacoes < 0) {
        printf("Aviso: arquivo %s indisponivel, pilha de operacoes iniciada vazia.\n", ARQ_OPERACOES);
    }

    printf("Dados carregados: %d equipamentos, %d movimentacoes.\n", qtd_equipamentos, qtd_movimentacoes);
    if (qtd_fila >= 0 && qtd_operacoes >= 0) {
        printf("Tambem restaurados: %d solicitacoes na fila, %d operacoes recentes.\n", qtd_fila, qtd_operacoes);
    }
}

void liberar_sistema(Sistema *sistema) {
    liberar_equipamentos(&sistema->equipamentos);
    liberar_fila(&sistema->fila);
    liberar_pilha(&sistema->operacoes);
    liberar_historico(&sistema->historico);
}

void encerrar_sistema(Sistema *sistema) {
    int salvar = 0;

    if (ler_sim_nao("Deseja salvar antes de sair? (s/n): ", &salvar) && salvar) {
        salvar_sistema(sistema);
    }

    liberar_sistema(sistema);
    printf("Memoria liberada. Encerrando o sistema.\n");
}
