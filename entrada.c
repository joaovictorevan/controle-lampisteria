#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <errno.h>
#include "entrada.h"

static void remover_espacos_extremos(char *texto) {
    int inicio = 0, fim = (int) strlen(texto) - 1, i;

    while (texto[inicio] != '\0' && isspace((unsigned char) texto[inicio])) {
        inicio++;
    }
    while (fim >= inicio && isspace((unsigned char) texto[fim])) {
        fim--;
    }

    for (i = 0; inicio + i <= fim; i++) {
        texto[i] = texto[inicio + i];
    }
    texto[i] = '\0';
}

/* Lê uma linha inteira com fgets, tira o '\n' e descarta o que passar do tamanho do buffer. */
int ler_linha(const char *rotulo, char *destino, int tamanho) {
    size_t tam;
    int c;

    printf("%s", rotulo);
    fflush(stdout);

    if (fgets(destino, tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return 0;
    }

    tam = strlen(destino);
    if (tam > 0 && destino[tam - 1] == '\n') {
        destino[tam - 1] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    destino[strcspn(destino, "\r")] = '\0';
    remover_espacos_extremos(destino);

    return 1;
}

int ler_texto(const char *rotulo, char *destino, int tamanho) {
    while (ler_linha(rotulo, destino, tamanho)) {
        if (destino[0] != '\0') {
            return 1;
        }
        printf("Erro: o campo nao pode ficar vazio.\n");
    }
    return 0;
}

int ler_inteiro(const char *rotulo, int minimo, int maximo, int *valor) {
    char linha[64];
    char *fim;
    long numero;

    while (ler_linha(rotulo, linha, sizeof(linha))) {
        errno = 0;
        numero = strtol(linha, &fim, 10);

        if (linha[0] == '\0' || *fim != '\0' || errno == ERANGE) {
            printf("Erro: entrada invalida, digite um numero inteiro.\n");
        } else if (numero < minimo || numero > maximo) {
            printf("Erro: valor fora do intervalo permitido (%d a %d).\n", minimo, maximo);
        } else {
            *valor = (int) numero;
            return 1;
        }
    }
    return 0;
}

int ler_sim_nao(const char *rotulo, int *resposta) {
    char linha[16];

    while (ler_linha(rotulo, linha, sizeof(linha))) {
        if (textos_iguais(linha, "s") || textos_iguais(linha, "sim")) {
            *resposta = 1;
            return 1;
        }
        if (textos_iguais(linha, "n") || textos_iguais(linha, "nao")) {
            *resposta = 0;
            return 1;
        }
        printf("Erro: responda s ou n.\n");
    }
    return 0;
}

static int data_valida(const char *data) {
    int dia, mes, ano, i;

    if (strlen(data) != 10 || data[2] != '/' || data[5] != '/') {
        return 0;
    }
    for (i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !isdigit((unsigned char) data[i])) {
            return 0;
        }
    }

    sscanf(data, "%d/%d/%d", &dia, &mes, &ano);
    return dia >= 1 && dia <= 31 && mes >= 1 && mes <= 12 && ano >= 1900;
}

/* Enter vazio usa a data de hoje. */
int ler_data(const char *rotulo, char destino[TAM_DATA]) {
    char linha[32];

    while (ler_linha(rotulo, linha, sizeof(linha))) {
        if (linha[0] == '\0') {
            data_atual(destino);
            return 1;
        }
        if (data_valida(linha)) {
            strcpy(destino, linha);
            return 1;
        }
        printf("Erro: data invalida, use o formato dd/mm/aaaa.\n");
    }
    return 0;
}

void data_atual(char destino[TAM_DATA]) {
    time_t agora = time(NULL);
    struct tm *local = localtime(&agora);

    if (local == NULL || strftime(destino, TAM_DATA, "%d/%m/%Y", local) == 0) {
        strcpy(destino, "--/--/----");
    }
}

int textos_iguais(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char) *a) != tolower((unsigned char) *b)) {
            return 0;
        }
        a++;
        b++;
    }
    return *a == *b;
}
