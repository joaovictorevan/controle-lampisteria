# O controle da lampisteria

Sistema em C para controlar o empréstimo de lanternas, autorresgatadores e demais equipamentos da lampisteria da mina: cadastro de equipamentos, fila de solicitações dos mineiros, atendimento por ordem de chegada, devoluções, manutenção, pilha de operações recentes, histórico de movimentações e persistência em arquivos binários.

Trabalho 2 de Introdução à Programação de Computadores, Engenharia de Computação, CEFET-MG Divinópolis.

## Vídeos

- Demonstração do sistema em funcionamento: _(link a adicionar)_
- Demonstração do código (arquitetura, estruturas de dados e decisões de projeto): _(link a adicionar)_

## Compilação e execução

No Linux:

```sh
make
./lampisteria
```

Sem o `make`:

```sh
gcc -Wall -Wextra -std=c99 -pedantic -o lampisteria *.c
./lampisteria
```

No Windows (MinGW) o mesmo comando gera `lampisteria.exe`. `make clean` apaga objetos e executável; `make limpar-dados` apaga os arquivos `.bin`.

Os arquivos de dados (`equipamentos.bin`, `historico.bin`, `fila.bin`, `operacoes.bin`) são criados na pasta de onde o programa é executado.

## Instruções de uso

O menu fica em loop até a opção 0. Cada dado é pedido em uma linha própria; textos podem ter espaços.

| Opção | O que faz |
|---|---|
| 1 | Cadastra um equipamento (id, descrição, categoria, patrimônio). Recusa id repetido. |
| 2 | Lista os equipamentos em ordem de id, com estado e responsável. |
| 3 | Busca por id ou lista todos os equipamentos de uma categoria. |
| 4 | Registra uma solicitação (nome, matrícula, categoria, local, data) e gera o protocolo. Enter na data usa a data de hoje. |
| 5 | Mostra a fila de solicitações na ordem de atendimento, sem remover. |
| 6 | Atende a primeira da fila emprestando o primeiro equipamento disponível da categoria. Sem equipamento, pergunta se mantém no início, recoloca no final ou cancela. |
| 7 | Registra a devolução de um equipamento emprestado. |
| 8 | Envia um equipamento disponível para manutenção, ou traz de volta um que está em manutenção. |
| 9 | Cancela a solicitação de um protocolo, sem mudar a ordem das demais. |
| 10 | Mostra tudo: equipamentos, fila, pilha (topo primeiro) e histórico (ordem cronológica). |
| 11 | Salva os dados em arquivos binários. |
| 12 | Carrega os arquivos binários e reconstrói as estruturas. |
| 0 | Pergunta se deve salvar, libera toda a memória e encerra. |

Categorias são texto livre (ex.: Lanterna, Autorresgatador, Detector de gas, Radio) e a comparação ignora maiúsculas e minúsculas: um pedido de "lanterna" é atendido por um equipamento cadastrado como "Lanterna".

## Organização dos módulos

| Arquivo | Responsabilidade |
|---|---|
| `main.c` | Só o menu: lê a opção e chama a função correspondente. |
| `lampisteria.h/.c` | Regras de negócio de cada opção do menu (validações, empréstimo, devolução, manutenção, cancelamento, salvar/carregar). Junta as quatro estruturas na struct `Sistema`. |
| `equipamentos.h/.c` | Lista encadeada ordenada de equipamentos: inserir, buscar, buscar disponível, listar, alterar estado, liberar. |
| `solicitacoes.h/.c` | Fila dinâmica (FIFO) de solicitações: enfileirar, desenfileirar, cancelar no meio, listar, liberar. |
| `operacoes.h/.c` | Pilha dinâmica de operações recentes: empilhar, listar a partir do topo, liberar. |
| `historico.h/.c` | Lista simplesmente encadeada do histórico de movimentações: inserir no fim, listar, liberar. |
| `arquivos.h/.c` | Gravação e leitura binária (`fwrite`/`fread`) de cada estrutura. |
| `entrada.h/.c` | Leitura segura do teclado com `fgets` (texto, inteiro com faixa, s/n, data), data atual e comparação de texto sem diferenciar maiúsculas. |

## Decisões de projeto

- **Dados separados do nó.** Cada estrutura tem uma struct só com os dados (`Equipamento`, `Solicitacao`, `Operacao`, `Movimentacao`) e uma struct de nó (`NoEquipamento` etc.) com os dados e o ponteiro `prox`. Assim o arquivo binário grava exatamente a struct de dados, sem nenhum ponteiro, e o carregamento só precisa criar os nós e religar.
- **Lista de equipamentos sempre ordenada.** A inserção percorre até o primeiro id maior ou igual: se for igual recusa (id repetido), senão insere ali. A busca por id para assim que passa do id procurado. O atendimento percorre a lista do início, então o "primeiro disponível" é o de menor id.
- **Fila com ponteiros de início e fim**, para enfileirar e desenfileirar em O(1). O cancelamento por protocolo remove do meio religando o anterior ao seguinte e corrige o `fim` quando remove o último. A opção "manter no início" usa `enfileirar_inicio`, que recoloca a solicitação na frente.
- **Protocolo sequencial guardado na fila** (`proximo_protocolo`), começando em 1. Ele não volta para 1 quando a fila esvazia e é salvo junto com a fila, para não repetir protocolos entre execuções.
- **Pilha numerada.** Cada operação recebe um número sequencial e a data do dia; a listagem começa pelo topo (mais recente). Só operações bem-sucedidas são empilhadas: as funções validam tudo antes e retornam cedo em caso de erro.
- **Histórico com ponteiro de fim.** Continua sendo lista simplesmente encadeada; o `fim` só evita percorrer a lista inteira a cada inserção.
- **Regra da matrícula.** Uma solicitação é recusada se a mesma matrícula já tem equipamento da mesma categoria emprestado. Também é recusada se a mesma matrícula já tem pedido da mesma categoria na fila, para a pessoa não acabar com dois equipamentos iguais.
- **Formato dos arquivos.** Cada arquivo começa com um `int` com a quantidade de registros, seguido dos registros. O arquivo da fila começa com o contador de protocolos. A pilha é gravada da base para o topo (função recursiva), assim ao carregar basta empilhar na ordem lida para o topo voltar a ser a operação mais recente.
- **Carregamento seguro.** Equipamentos e histórico (obrigatórios) são lidos primeiro em estruturas temporárias. Só se a leitura der certo a memória atual é liberada e substituída; se o arquivo não existir ou estiver corrompido, os dados em uso continuam intactos. Fila e pilha são opcionais: sem esses arquivos, começam vazias.
- **Entrada robusta.** Toda leitura passa por `fgets`, tira o `\n` (e o `\r` de arquivos do Windows), descarta o excesso de linhas longas e remove espaços nas pontas. Números são convertidos com `strtol` e validados por faixa; entrada inválida é pedida de novo.

## Testes realizados

Os roteiros ficam na pasta `testes/` e podem ser executados redirecionando a entrada:

```sh
rm -f *.bin
./lampisteria < testes/sessao1_exemplos_1a5.txt
./lampisteria < testes/sessao2_carregamento.txt
./lampisteria < testes/sessao3_erros.txt
```

1. **`sessao1_exemplos_1a5.txt`**: reproduz os exemplos 1 a 5 do enunciado na mesma sessão e termina salvando (início do exemplo 6). Conferido: cadastro fora de ordem listado em ordem de id; recusa do id 101 repetido; protocolos 1, 2 e 3; atendimento dos dois primeiros; Detector de gas indisponível e recolocado no final; devolução de equipamento não emprestado recusada; manutenção de equipamento emprestado recusada; solicitação recusada para quem já tem Autorresgatador; devolução, manutenção, id inexistente, cancelamento e cancelamento repetido; pilha com as 12 operações e histórico com as 5 movimentações, sem as tentativas recusadas.
2. **`sessao2_carregamento.txt`**: nova execução (exemplo 6). Lista vazia, carrega "3 equipamentos, 5 movimentacoes" e a listagem volta igual, com o 102 emprestado a Bruno Lima e o 103 em manutenção.
3. **`sessao3_erros.txt`**: opção inválida (texto e número fora da faixa), fila vazia ao listar, atender e cancelar, lista vazia ao buscar e listar, id negativo e não numérico, entrada e saída de manutenção, data inválida, pedido duplicado na fila, categoria com maiúsculas diferentes, "manter no início" e "cancelar" na falta de equipamento, e carregamento substituindo os dados em memória.

Compilado em Linux (gcc 16.2, via container Docker `gcc:latest`) e em Windows (MinGW gcc 6.3) com `gcc -Wall -Wextra -std=c99 -pedantic`, sem warnings.

As três sessões também foram executadas no Linux com `valgrind --leak-check=full`: 0 erros e 0 bytes alocados ao final em todas, ou seja, toda a memória dinâmica é liberada.

As structs são zeradas com `memset` antes de serem preenchidas, para que os bytes depois do `\0` dos textos não gravem lixo de memória nos arquivos binários.

## Limitações conhecidas

- Os campos de texto têm tamanho fixo (nome 59 caracteres, descrição 59, categoria 39 etc.); o excedente é descartado.
- Acentos funcionam como texto comum, mas a comparação sem maiúsculas só vale para letras sem acento ("Radio" e "RADIO" são iguais, "Rádio" e "Radio" não).
- A data da solicitação é validada só no formato e em faixas simples (dia 1 a 31, mês 1 a 12); não verifica, por exemplo, 31/02.
- Os arquivos binários dependem do tamanho das structs: arquivos gravados por um executável compilado em outra arquitetura ou com outra versão das structs não devem ser lidos.
- As operações registram a data do dia, não a hora.
