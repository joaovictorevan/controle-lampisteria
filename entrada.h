#ifndef ENTRADA_H
#define ENTRADA_H

#define TAM_NOME 60
#define TAM_MATRICULA 20
#define TAM_DESCRICAO 60
#define TAM_CATEGORIA 40
#define TAM_PATRIMONIO 20
#define TAM_LOCAL 60
#define TAM_DATA 11

/* Funções de leitura retornam 0 quando a entrada padrão termina (EOF). */
int ler_linha(const char *rotulo, char *destino, int tamanho);
int ler_texto(const char *rotulo, char *destino, int tamanho);
int ler_inteiro(const char *rotulo, int minimo, int maximo, int *valor);
int ler_sim_nao(const char *rotulo, int *resposta);
int ler_data(const char *rotulo, char destino[TAM_DATA]);

void data_atual(char destino[TAM_DATA]);
int textos_iguais(const char *a, const char *b);

#endif
