#include <stdio.h>
#include "entrada.h"
#include "lampisteria.h"

static void exibir_menu(void) {
    printf("\n===== Controle da Lampisteria =====\n");
    printf(" 1 - Cadastrar equipamento\n");
    printf(" 2 - Listar equipamentos\n");
    printf(" 3 - Buscar equipamento\n");
    printf(" 4 - Registrar solicitacao\n");
    printf(" 5 - Listar solicitacoes pendentes\n");
    printf(" 6 - Atender proxima solicitacao\n");
    printf(" 7 - Registrar devolucao\n");
    printf(" 8 - Alterar manutencao\n");
    printf(" 9 - Cancelar solicitacao\n");
    printf("10 - Mostrar estado do sistema\n");
    printf("11 - Salvar dados\n");
    printf("12 - Carregar dados\n");
    printf(" 0 - Sair\n");
}

int main(void) {
    Sistema sistema;
    int opcao;

    iniciar_sistema(&sistema);

    do {
        exibir_menu();
        if (!ler_inteiro("Opcao: ", 0, 12, &opcao)) {
            opcao = 0;
        }
        printf("\n");

        switch (opcao) {
            case 1:
                cadastrar_equipamento(&sistema);
                break;
            case 2:
                mostrar_equipamentos(&sistema);
                break;
            case 3:
                buscar_equipamentos(&sistema);
                break;
            case 4:
                registrar_solicitacao(&sistema);
                break;
            case 5:
                mostrar_solicitacoes(&sistema);
                break;
            case 6:
                atender_solicitacao(&sistema);
                break;
            case 7:
                registrar_devolucao(&sistema);
                break;
            case 8:
                alterar_manutencao(&sistema);
                break;
            case 9:
                cancelar_pedido(&sistema);
                break;
            case 10:
                mostrar_estado(&sistema);
                break;
            case 11:
                salvar_sistema(&sistema);
                break;
            case 12:
                carregar_sistema(&sistema);
                break;
            case 0:
                encerrar_sistema(&sistema);
                break;
        }
    } while (opcao != 0);

    return 0;
}
