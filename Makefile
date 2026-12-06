CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pedantic
OBJS = main.o entrada.o equipamentos.o solicitacoes.o operacoes.o historico.o arquivos.o lampisteria.o
EXEC = lampisteria

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f $(OBJS) $(EXEC) $(EXEC).exe

limpar-dados:
	rm -f equipamentos.bin historico.bin fila.bin operacoes.bin

.PHONY: clean limpar-dados
