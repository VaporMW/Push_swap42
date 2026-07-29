# PROJECT_REVIEW.md

Revisao completa do push_swap: auditoria, correcoes, algoritmos, bonus e testes.
Escrito em portugues simples, sem acentos.

---

## 1. Visao geral

### O que e o push_swap

O push_swap recebe uma lista de numeros inteiros e **nao imprime os numeros
ordenados**. Ele imprime a *receita*: a sequencia de operacoes que, se voce
executar na mao, deixa a pilha ordenada.

Quem confere a receita e o checker.

### A pilha A

E a pilha que recebe os numeros. O primeiro argumento e o topo. No fim de tudo
ela precisa estar ordenada do menor para o maior, de cima para baixo.

### A pilha B

Comeca vazia. E o espaco de trabalho. Os algoritmos tiram valores de A, guardam
em B numa ordem conveniente e depois devolvem. No fim ela precisa estar vazia.

### Objetivo

Gerar a menor lista possivel de operacoes. Menos operacoes = nota melhor.

### O que conta como operacao

Cada linha impressa na saida padrao conta como 1 operacao:

`sa` `sb` `ss` `pa` `pb` `ra` `rb` `rr` `rra` `rrb` `rrr`

Detalhe importante: `rr` conta como **uma** operacao mesmo movendo as duas
pilhas. Isso e a base da funcao de custo usada no projeto.

---

## 2. Estrutura do projeto

### Raiz

| Arquivo | O que faz |
|---|---|
| `Makefile` | Regras `all`, `bonus`, `clean`, `fclean`, `re`. Compila o obrigatorio e o bonus com objetos compartilhados. |
| `main.c` | Ponto de entrada do push_swap. Cria as pilhas, chama o parser, calcula a desordem, escolhe a estrategia, imprime o bench e libera tudo. |
| `checker_bonus.c` | Ponto de entrada do checker (bonus). Usa o mesmo parser e as mesmas operacoes do push_swap. |
| `README.md` | Documentacao exigida pelo subject. |
| `PROJECT_REVIEW.md` | Este documento. |
| `tester.sh` | Bateria de testes. |
| `checker_linux` | Checker oficial fornecido pela 42 (binario, so leitura). |

### includes/

| Arquivo | O que faz |
|---|---|
| `push_swap.h` | Structs `t_stack`, `t_move`, `t_strategy` e todos os prototipos. |
| `checker_bonus.h` | Inclui `push_swap.h` e adiciona os 3 prototipos exclusivos do checker. |

### srcs/operations/

Ligados a `op_log.c`, que e o unico lugar que imprime e conta operacoes.

| Arquivo | Conteudo |
|---|---|
| `op_log.c` | Incrementa o contador da operacao, incrementa o total e imprime o nome. Se `is_checker` estiver ligado, conta mas nao imprime. |
| `swap.c` | `sa`, `sb`, `ss` |
| `push.c` | `pa`, `pb` |
| `rotate.c` | `ra`, `rb`, `rr` |
| `reverse_rotate.c` | `rra`, `rrb`, `rrr` |

As combinadas (`ss`, `rr`, `rrr`) chamam as atomicas com `print = 0` e imprimem
so o nome combinado. Assim uma linha na saida = uma operacao de verdade.

### srcs/sort/

| Arquivo | Conteudo |
|---|---|
| `sort_init.c` | Zera a `t_strategy` e define `adaptive` como modo padrao. |
| `sort_strategy.c` | Le `opt->sort_mode` e chama a estrategia certa. |
| `sort_adaptative.c` | Escolhe o metodo interno pela desordem. |
| `sort_small.c` | Caso base de 2 a 5 elementos. Exporta `sort_three`, usada por outras estrategias. |
| `sort_insertion.c` | Estrategia `--simple`, O(n^2). |
| `sort_chunk.c` | Estrategia `--medium`, O(n*sqrt(n)). |
| `sort_radix.c` | Estrategia `--complex`, O(n log n). |
| `sort_greedy.c` | Metodo interno do modo adaptativo para desordem alta. |
| `sort_cost.c` | Motor de reinsercao por custo, compartilhado. Calcula o destino em A, escolhe o candidato mais barato de B e alinha A no final. |
| `sort_move.c` | Aritmetica de rotacao com sinal, formula de custo e execucao do movimento (usa `rr`/`rrr` quando da). |
| `sort_print_bench.c` | Saida do `--bench` em stderr. |

Como se conectam: `main.c` -> `sort_strategy.c` -> estrategia -> (`sort_cost.c`
+ `sort_move.c`) -> `srcs/operations/`.

### srcs/utils/parser_utils/

| Arquivo | Conteudo |
|---|---|
| `parser_parse_args.c` | Faz o split do argumento, roda as duas validacoes e, em caso de erro, chama `parser_error_exit`. |
| `parser_check.c` | Valida formato, flags, duplicatas e limites de int. |
| `parser_free.c` | Libera o array do split. |

### srcs/utils/stack_utils/

| Arquivo | Conteudo |
|---|---|
| `stack_init.c` | Percorre `argv`, chama o parser e insere os numeros. |
| `stack_append.c` | Cria o no e coloca no fim. Retorna 0 se o malloc falhar. |
| `stack_assign_index.c` | Converte valores em indices 0..n-1. |
| `stack_disorder.c` | Calcula a desordem exatamente como o pseudocodigo do subject. |
| `stack_is_sorted.c` | Diz se a pilha ja esta ordenada. |
| `stack_size.c` | Conta os nos. |
| `stack_free.c` | Libera a lista e zera o ponteiro. |

### srcs/utils/libft_utils/

`ft_split`, `ft_atol`, `ft_isdigit`, `ft_isnumber`, `ft_strlen`, `ft_strncmp`,
`ft_lstnew`, `ft_lstlast`, `ft_lstadd_back`, `ft_lstfind`, `ft_putstr_fd`,
`ft_putnbr_long_fd`, `ft_putdouble_fd`.

### srcs/checker/

| Arquivo | Conteudo |
|---|---|
| `checker_read_bonus.c` | Le uma linha da entrada padrao usando so `read`. |
| `checker_exec_bonus.c` | Traduz o texto da linha para a operacao e roda o laco principal. |

---

## 3. Arquivos criados

| Arquivo | Por que foi criado |
|---|---|
| `srcs/sort/sort_move.c` | A aritmetica de rotacao (sinal, custo, `rr`/`rrr`) era repetida em varios lugares. Agora existe uma vez so. |
| `srcs/sort/sort_cost.c` | Motor de reinsercao por custo. Antes cada estrategia devolvia B para A do seu jeito, sempre pegando o maior. Era caro. |
| `srcs/sort/sort_insertion.c` | Nova estrategia `--simple`. A antiga era selection sort puro e gastava o mesmo numero de operacoes mesmo quando a entrada ja estava quase ordenada. |
| `srcs/sort/sort_greedy.c` | Metodo do regime de desordem alta do adaptativo. E o que fez o padrao sair de 6464 para 4312 operacoes em 500 numeros. |
| `checker_bonus.c` | Main do checker. O bonus nao existia. |
| `srcs/checker/checker_read_bonus.c` | Leitura de linha da entrada padrao, so com `read`, sem variavel global. |
| `srcs/checker/checker_exec_bonus.c` | Reconhecimento e execucao das instrucoes. |
| `includes/checker_bonus.h` | Header do bonus, exigido pelo subject (`*.h, *.c`). |
| `PROJECT_REVIEW.md` | Este documento. |

Arquivo removido: `srcs/utils/stack_utils/stack_print.c`. Ele nao estava no
`Makefile` nem declarado no header, entao nunca era compilado nem chamado. Era
codigo morto.

---

## 4. Arquivos modificados

### `includes/push_swap.h`

* **Problema**: faltavam os prototipos novos; o campo `count_only` da
  `t_strategy` nunca era escrito em lugar nenhum (campo morto).
* **Mudanca**: `count_only` virou `is_checker`, que agora tem dois usos reais
  (nao imprimir operacoes e recusar as flags de estrategia). Adicionada a struct
  `t_move` e os prototipos das funcoes novas.
* **Comportamento**: nenhum, no push_swap. Habilitou o bonus reutilizar tudo.

### `main.c`

* **Problema**: com so flags e nenhum numero (`./push_swap --bench`), o programa
  seguia adiante com a pilha vazia e chegava a imprimir o cabecalho do bench.
* **Mudanca**: se a pilha A ficar vazia depois do parsing, retorna 0 sem
  imprimir nada.
* **Comportamento**: `./push_swap --bench` agora nao imprime nada, igual a
  `./push_swap` sem argumento.

### `Makefile`

* **Problema**: nao existia a regra `bonus`; os objetos nao dependiam do header,
  entao mudar `push_swap.h` nao recompilava nada; a flag `-g` estava na versao
  final.
* **Mudanca**: regras `all` e `bonus` separadas com lista de fontes comum,
  dependencia dos headers na regra `%.o`, `-g` removida, `.PHONY` atualizado.
* **Comportamento**: `make bonus` gera `./checker`. Nenhum dos dois relinka.

### `srcs/sort/sort_strategy.c`

* **Problema**: o `else` final mandava qualquer modo desconhecido para o radix, e
  `--simple` apontava para `sort_small`, que era selection sort.
* **Mudanca**: `--simple` vai para `sort_insertion`, `--complex` e testado
  explicitamente e o `else` agora e o adaptativo (o padrao real).
* **Comportamento**: `--simple` ficou adaptativo a entradas quase ordenadas.

### `srcs/sort/sort_adaptative.c`

* **Problema**: no regime de desordem alta chamava o radix, que gasta sempre
  1084 operacoes em 100 numeros.
* **Mudanca**: desordem baixa vai para `sort_insertion`, media para
  `sort_chunk`, alta para `sort_greedy`.
* **Comportamento**: e a mudanca com maior impacto no numero de operacoes.

### `srcs/sort/sort_chunk.c`

* **Problema**: tres coisas. A distribuicao so girava com `ra` (nunca `rra`), a
  devolucao procurava o maior de B e girava ate ele (custava ~3200 operacoes em
  500 numeros, mais da metade do total) e a janela era pequena demais.
* **Mudanca**: passou a escolher o lado mais curto (`ra` ou `rra`), a devolucao
  usa o motor de custo, e a largura da janela virou `floor(sqrt(n)) * 5` depois
  de medicao.
* **Comportamento**: 500 numeros caiu de ~5995 para ~4645 operacoes em media.

### `srcs/sort/sort_radix.c`

* **Problema**: chamava `stack_assign_index` de novo (ja feito no `main.c`) e
  rodava todas as passagens mesmo se a pilha ja tivesse ficado ordenada.
* **Mudanca**: reindexacao removida, teste de ordenado a cada passagem e
  entradas de ate 5 elementos vao para o caso base.
* **Comportamento**: em 100 e 500 numeros aleatorios o total nao muda (1084 e
  6784). Em entradas pequenas ou parcialmente ordenadas gasta menos.

### `srcs/sort/sort_small.c`

* **Problema**: `sort_three` era `static` e a mesma logica seria duplicada nas
  estrategias novas.
* **Mudanca**: `sort_three` virou publica.
* **Comportamento**: nenhum.

### `srcs/sort/sort_init.c` e `srcs/operations/op_log.c`

* **Mudanca**: `count_only` virou `is_checker`.
* **Comportamento**: nenhum no push_swap; e o que faz o checker executar sem
  imprimir.

### `srcs/sort/sort_print_bench.c`

* **Problema**: `ft_strncmp(mode, "complex", 7)` comparava 7 caracteres, ou seja
  nao chegava a comparar o terminador de `"complex"`. Funcionava por sorte.
* **Mudanca**: tamanhos corrigidos, o adaptativo virou funcao separada e o nome
  do metodo interno passou a aparecer.
* **Comportamento**: o bench agora escreve, por exemplo,
  `Adaptive / cost driven insertion / O(n log n)`.

### `srcs/utils/parser_utils/parser_parse_args.c`

* **Problema**: se o `ft_split` devolvesse `NULL` (malloc sem memoria), o
  ponteiro era usado adiante.
* **Mudanca**: teste de `NULL` antes de validar. `parser_fatal_error` virou
  publica com o nome `parser_error_exit`.
* **Comportamento**: falta de memoria agora vira `Error` limpo em vez de crash.

### `srcs/utils/parser_utils/parser_check.c`

* **Mudanca**: quando `is_checker` esta ligado, qualquer flag de estrategia e
  recusada.
* **Comportamento**: `./checker --simple 3 2 1` responde `Error`.

### `srcs/utils/stack_utils/stack_append.c` e `stack_init.c`

* **Problema**: `ft_lstnew` podia devolver `NULL` e o numero era descartado em
  silencio. O programa continuaria e ordenaria uma pilha incompleta.
* **Mudanca**: `stack_append` devolve 0 na falha, `stack_init` propaga e chama
  `parser_error_exit`.
* **Comportamento**: falha de alocacao vira `Error` e saida 1, sem vazamento.

### `srcs/utils/libft_utils/ft_putdouble_fd.c`

* **Problema**: truncava em vez de arredondar. Uma desordem de 49.996% saia como
  `49.99%`.
* **Mudanca**: soma meia unidade da ultima casa antes de separar.
* **Comportamento**: as duas casas decimais do bench agora arredondam certo.

### `tester.sh`

* Reescrito. Detalhes na secao 12.

### `README.md`

* Atualizado: estrutura de arquivos, descricao dos algoritmos, tabela de
  complexidade, resultados medidos e secao do bonus.

---

## 5. Parser explicado de forma simples

### Como os argumentos chegam

`stack_init` percorre `argv` do indice 1 ate `argc - 1`. Cada argumento e
tratado separadamente, na ordem.

### Como uma string com varios numeros e separada

`ft_split(arg, ' ')` corta no espaco. Ele ignora espacos repetidos e espacos no
comeco e no fim, entao `"  3   1   2  "` vira exatamente `["3", "1", "2"]`.

Se o argumento for `""` ou so espacos, o split devolve um array vazio. O parser
trata isso como erro, que e o que o subject pede (`./checker "" 1` -> `Error`).

### Como cada numero e validado

`ft_isnumber` aceita, nesta ordem:

1. um `+` ou um `-` opcional, so um;
2. depois disso, pelo menos um digito;
3. e nada alem de digitos ate o fim.

Por isso caem fora: `12abc`, `1.0`, `++1`, `--1`, `+-1`, `-` sozinho, `+`
sozinho, string vazia, e qualquer coisa com tabulacao.

Um token que nao passe no `ft_isnumber` so e aceito se for uma flag conhecida
(`--bench`, `--simple`, `--medium`, `--complex`, `--adaptive`). Qualquer outra
coisa comecando com `--` e erro.

### Como o overflow e detectado

`ft_atol` acumula digito a digito e, **a cada digito**, verifica se o valor com
sinal ja passou de `INT_MAX` ou ficou abaixo de `INT_MIN`. Se passou, para na
hora e devolve `LONG_MAX` como marcador.

Verificar dentro do laco e o ponto importante: o acumulador nunca chega perto de
estourar o `long`, entao nao existe comportamento indefinido nem com uma string
de cem digitos.

Depois, `parser_check_dup_and_limits` compara o resultado com `INT_MAX` e
`INT_MIN`. Como o marcador e maior que `INT_MAX`, ele cai no mesmo caminho de
erro.

### Como as duplicatas sao detectadas

Em dois lugares, porque os numeros chegam em argumentos diferentes:

* `ft_lstfind` procura o valor entre os numeros ja inseridos na pilha, ou seja,
  nos argumentos anteriores;
* `is_dup_in_dst` procura o valor entre os tokens **anteriores do mesmo
  argumento**, que ainda nao foram inseridos.

Juntos cobrem `./push_swap "1 2 2"` e `./push_swap "1 2" "3 1"`.

### Como a memoria e liberada quando da erro

`parser_error_exit(array, pilha)` faz sempre as tres coisas na mesma ordem:

1. libera o array de strings do split;
2. percorre a pilha liberando no por no;
3. escreve `Error\n` no stderr e sai com codigo 1.

Nada e impresso na saida padrao. Os argumentos anteriores ja tiveram o array
liberado no fim de cada volta do laco.

---

## 6. Indexacao

### O que e um indice

E a posicao que o valor ocuparia se a pilha estivesse ordenada. O menor valor
tem indice 0, o segundo menor tem indice 1, e assim por diante.

### Por que converter

Porque os valores reais podem ser qualquer coisa entre `INT_MIN` e `INT_MAX`, e
isso atrapalha:

* comparar negativo com positivo exige cuidado;
* o radix precisaria olhar 32 bits sempre;
* os chunks precisariam calcular faixas de valores muito espalhados.

Com indices, o conjunto e sempre `0, 1, 2, ..., n-1`. Sem buracos, sem sinal.

### Exemplo

```text
Valores:   42   -10   100    7
Indices:    2     0     3    1
```

O `-10` e o menor, entao indice 0. O `7` e o segundo menor, indice 1. E assim
por diante. A pilha continua guardando os valores originais; o indice e so um
campo extra em cada no.

### Como isso ajuda o radix

O maior indice e `n - 1`. Para 100 numeros o maior indice e 99, que cabe em 7
bits. Sao 7 passagens em vez de 32.

### Como isso ajuda os chunks

A janela do chunk e uma faixa de indices, tipo "de 0 a 49". Como os indices sao
contiguos, dizer "os 50 menores" e so testar `indice < 50`. Com valores reais
seria preciso descobrir onde cortar.

---

## 7. Algoritmos pequenos

Todas as quatro estrategias mandam entradas de ate 5 elementos para
`sort_small`. Isso e proposital: com 5 elementos a desordem muda muito com uma
unica inversao, e um algoritmo geral gastaria mais operacoes do que um caso
tratado a mao.

### Dois numeros

Se o de cima for maior que o de baixo, um `sa`. Senao, nada.

Pior caso: **1 operacao**.

### Tres numeros

Sao 6 arranjos possiveis, e `sort_three` trata cada um explicitamente. Chamando
os valores de v0 (topo), v1 e v2:

| Situacao | Operacoes |
|---|---|
| v0 < v1 < v2 | nenhuma |
| v1 < v0 < v2 | `sa` |
| v2 < v0 < v1 | `rra` |
| v1 < v2 < v0 | `ra` |
| v0 < v2 < v1 | `rra` `sa` |
| v2 < v1 < v0 | `sa` `rra` |

Pior caso: **2 operacoes**. Nao da para fazer melhor: quatro dos seis arranjos
precisam de pelo menos duas operacoes.

### Quatro numeros

1. Achar o menor.
2. Girar pelo lado mais curto ate ele ficar no topo (no maximo 2 operacoes num
   monte de 4).
3. `pb`.
4. Ordenar os tres que sobraram com `sort_three`.
5. `pa`.

Pior caso: **6 operacoes**.

### Cinco numeros

Mesma ideia, so que empurrando dois:

1. menor para o topo, `pb`;
2. menor dos que sobraram para o topo, `pb`;
3. `sort_three`;
4. `pa`, `pa`.

Os dois valores voltam na ordem certa sozinhos, porque o segundo `pb` colocou o
menor no topo de B.

Pior caso: **10 operacoes**.

### Por que essa estrategia

Ela e simples de conferir na defesa, tem pior caso conhecido e nao precisa de
tabela de casos gigante. Todos os 152 arranjos possiveis de 2 a 5 elementos
foram testados nas 5 formas de chamar o programa, sem nenhuma falha.

---

## 8. Radix explicado de forma facil

O radix e a estrategia `--complex`. Continua no projeto porque e o exemplo mais
direto de O(n log n) citado pelo subject.

### O que ele faz

Ordena olhando os **bits do indice**, do menos significativo para o mais
significativo. Uma passagem por bit.

### Por que bits do indice

Porque os indices vao de 0 a n-1. Para 100 numeros o maior e 99 = `1100011` em
binario: 7 bits, logo 7 passagens. Se olhasse o valor real precisaria de 32.

A conta dos bits e:

```text
bits = quantas vezes da para dividir (n - 1) por 2 ate chegar em 0
```

### O que acontece em cada passagem

Para o bit atual, olha cada elemento de A exatamente uma vez:

* **bit 0 -> vai para B** com `pb`;
* **bit 1 -> fica em A** e vai para o fundo com `ra`.

Depois que todos foram olhados, devolve tudo de B para A com `pa`.

### Quando os elementos voltam

No fim de cada passagem, sempre. E aqui esta o truque: `pb` inverte a ordem ao
empilhar e `pa` inverte de novo ao desempilhar. As duas inversoes se cancelam,
entao o grupo do bit 0 volta na ordem relativa original, por cima do grupo do
bit 1. Isso e o que faz o radix ser estavel, e sem estabilidade ele nao
funcionaria.

### Por que termina ordenado

Depois da passagem do bit k, os elementos estao ordenados pelos k+1 bits mais
baixos. Quando a ultima passagem termina, todos os bits do indice foram
considerados, entao a ordem esta completa.

### Exemplo passo a passo

Indices na pilha A, topo primeiro: `[3, 1, 2, 0]`. Sao 4 elementos, entao 2 bits.

**Passagem do bit 0** (o bit que diz se e par ou impar):

| Passo | Topo | bit 0 | Acao | A depois | B depois |
|---|---|---|---|---|---|
| 1 | 3 | 1 | `ra` | `[1,2,0,3]` | `[]` |
| 2 | 1 | 1 | `ra` | `[2,0,3,1]` | `[]` |
| 3 | 2 | 0 | `pb` | `[0,3,1]` | `[2]` |
| 4 | 0 | 0 | `pb` | `[3,1]` | `[0,2]` |
| 5 | - | - | `pa` | `[0,3,1]` | `[2]` |
| 6 | - | - | `pa` | `[2,0,3,1]` | `[]` |

A ficou `[2, 0, 3, 1]`: primeiro os pares (2 e 0), depois os impares (3 e 1).
Custo: 6 operacoes.

**Passagem do bit 1**:

| Passo | Topo | bit 1 | Acao | A depois | B depois |
|---|---|---|---|---|---|
| 1 | 2 | 1 | `ra` | `[0,3,1,2]` | `[]` |
| 2 | 0 | 0 | `pb` | `[3,1,2]` | `[0]` |
| 3 | 3 | 1 | `ra` | `[1,2,3]` | `[0]` |
| 4 | 1 | 0 | `pb` | `[2,3]` | `[1,0]` |
| 5 | - | - | `pa` | `[1,2,3]` | `[0]` |
| 6 | - | - | `pa` | `[0,1,2,3]` | `[]` |

Ordenado. Total: 12 operacoes.

### Para quais tamanhos ele e usado

Somente quando o usuario pede `--complex`. Entradas de ate 5 elementos vao para
o caso base.

### E as 1084 operacoes?

**Sim, o radix era o responsavel** — e nao por bug nenhum.

O custo de uma passagem e sempre:

```text
n operacoes (cada elemento recebe pb ou ra) + (quantidade de zeros) operacoes pa
```

A quantidade de zeros de cada bit depende **so de n**, nunca da ordem da
entrada. Para n = 100, com 7 bits:

| bit | quantos indices de 0..99 tem esse bit em 0 |
|---:|---:|
| 0 | 50 |
| 1 | 50 |
| 2 | 52 |
| 3 | 52 |
| 4 | 52 |
| 5 | 64 |
| 6 | 64 |
| **soma** | **384** |

```text
total = 7 * 100 + 384 = 1084
```

Por isso o `--complex` imprime **exatamente 1084** operacoes para qualquer
permutacao de 100 numeros, e **exatamente 6784** para qualquer permutacao de
500 (9 * 500 + 2284). Rodar mil vezes da o mesmo numero mil vezes.

O que estava errado nao era o radix, era **quem chamava o radix**. O modo
adaptativo mandava toda entrada com desordem maior ou igual a 0.50 para ele. E
uma lista embaralhada de verdade tem desordem em volta de 0.50, entao cerca de
metade dos testes de 100 numeros caia no radix e devolvia 1084 — acima do limite
de 700 do nivel "excelente".

A correcao foi trocar o metodo do regime de desordem alta, nao mexer no radix.

---

## 9. Chunks explicados de forma facil

Estrategia `--medium`, e tambem o regime de desordem media do adaptativo.

### Como o tamanho do chunk e escolhido

Nao e valor fixo nem tabela. E formula:

```text
raiz  = maior inteiro r tal que r * r <= n
chunk = raiz * 5
```

Valores reais:

| n | raiz | largura da janela | quantas janelas cabem |
|---:|---:|---:|---:|
| 100 | 10 | 50 | 2 |
| 500 | 22 | 110 | 4.5 |
| 2500 | 50 | 250 | 10 |
| 10000 | 100 | 500 | 20 |

### Por que o fator 5

Foi **medido**, nao chutado. O codigo antigo usava `raiz * 3 / 2`. Testei os
fatores 1, 5/4, 3/2, 7/4, 2, 5/2, 3, 7/2, 4, 9/2, 5, 6, 8, 10 e 14 sobre os
mesmos conjuntos fixos de entrada:

| fator | 100 numeros (media) | 500 numeros (media) |
|---|---:|---:|
| 1 | 722 | 5154 |
| 3/2 (antigo) | 654 | 4697 |
| 3 | 635 | 4446 |
| 4 | 632 | 4204 |
| **5** | **633** | **4165** |
| 6 | 633 | 4240 |
| 10 | 663 | 4536 |
| 14 | 669 | 4754 |

O fundo da curva esta entre 4 e 5. Janela pequena demais gasta muita rotacao em
A procurando o proximo elemento. Janela grande demais empurra tudo para B sem
organizar nada, e a devolucao fica cara. Escolhi 5 porque foi o que deu o menor
pior caso nas duas medidas.

Qualquer fator constante mantem a quantidade de janelas proporcional a
`sqrt(n)`, entao a classe O(n*sqrt(n)) nao muda.

### O que acontece com os indices

A janela e uma faixa de indices com um limite superior `end`, que comeca em
`chunk` e **sobe 1 a cada elemento empurrado**. Um elemento e "elegivel" quando
o indice dele e menor que `end`. Isso significa que os menores indices vao
primeiro e os maiores ficam para o fim.

### Como o programa decide o que mandar para B

Enquanto A tiver mais de 3 elementos:

1. Percorre A uma vez (so leitura, sem gastar operacao) e anota **a primeira** e
   **a ultima** posicao com indice menor que `end`.
2. Compara as duas distancias: descer a partir do topo custa `primeira`
   operacoes de `ra`; subir a partir do fundo custa `tamanho - ultima` operacoes
   de `rra`.
3. Gira pelo lado mais curto.
4. `pb`.
5. Se o indice estiver na metade de baixo da janela (`indice < end - chunk/2`),
   faz um `rb`.
6. `end` sobe 1.

### Quando usa ra, rra, rb ou rrb

* `ra` / `rra`: so no passo 3, para trazer o proximo elegivel ao topo, sempre
  pelo lado mais curto.
* `rb`: so no passo 5, para afundar os indices pequenos em B.
* `rrb`: nao aparece na distribuicao. Ele so entra na devolucao, quando o motor
  de custo decide que subir pelo fundo de B sai mais barato.

### Por que o rb do passo 5 importa

Sem ele, B fica com os valores em ordem quase aleatoria e a devolucao precisa
girar muito. Com ele, os indices grandes ficam perto do topo de B e os pequenos
perto do fundo, que e exatamente a forma que a devolucao quer: ela precisa
devolver do maior para o menor.

### Como os elementos voltam de B para A

Os 3 que sobraram em A sao ordenados com `sort_three`. A partir dai A esta
ordenada, e o motor de custo (secao 10) devolve tudo escolhendo, a cada passo,
o elemento de B mais barato de inserir.

### Por que isso reduz operacoes

A versao antiga fazia diferente: procurava o **maior** de B, girava B ate ele e
dava `pa`. Como precisava sempre daquele elemento especifico, pagava a rotacao
inteira, sem escolha. Medindo com `--bench` em 500 numeros, aquela devolucao
sozinha custava cerca de 3200 das 5995 operacoes.

O motor de custo pode escolher entre todos os elementos de B, e quase sempre
existe algum que sai por 0, 1 ou 2 operacoes.

### Exemplo conceitual com 100 argumentos

Com n = 100 os indices vao de 0 a 99, a raiz e 10 e a janela tem largura 50.

1. **Inicio**: `end = 50`. Cerca de metade dos elementos de A sao elegiveis
   (indices 0 a 49). Como sao muitos e estao espalhados, quase sempre tem um
   elegivel a 1 ou 2 posicoes do topo ou do fundo. As rotacoes sao curtas.
2. **O que o programa procura em A**: o elegivel mais proximo de uma das duas
   pontas. Nunca o menor, nunca um especifico. Isso e o que mantem a
   distribuicao barata.
3. **Por que manda esses para B**: porque sao os menores indices, e os menores
   precisam terminar no topo de A. Mandando eles primeiro, eles ficam no fundo
   de B e voltam por ultimo, que e a ordem certa.
4. **Como organiza B**: enquanto `end` esta em 50, a metade de baixo da janela e
   `indice < 25`. Todo elemento com indice menor que 25 leva um `rb` e afunda.
   Os de 25 a 49 ficam no topo. Conforme `end` sobe, esse corte sobe junto. No
   fim, B esta aproximadamente decrescente de cima para baixo.
5. **Fim da distribuicao**: sobram em A os 3 maiores indices (97, 98, 99),
   porque `end` so alcanca eles no final. `sort_three` resolve.
6. **Recuperacao**: o motor de custo tira de B sempre o mais barato. Como B esta
   quase decrescente, normalmente o mais barato tambem e o maior que falta.
7. **Por que A termina ordenada**: a cada `pa` o elemento entra exatamente na
   posicao que mantem A circularmente ordenada. Quando B esvazia, A e uma lista
   ordenada girada, e uma ultima rotacao pelo lado mais curto poe o menor no
   topo.

Resultado medido em 100 conjuntos aleatorios de 100 numeros: minimo 566, maximo
682, media 631.

---

## 10. Escolha adaptativa

### O motor de custo (usado por tres estrategias)

Antes de falar da escolha, o pedaco comum. Ele so funciona porque A e mantida
**circularmente ordenada**: lendo do topo e dando a volta no fundo, os valores
sobem, com exatamente uma descida.

A cada rodada:

1. Para cada elemento de B, descobre onde ele teria que entrar em A: na posicao
   do menor valor de A que seja maior que ele. Se ele for maior que todos, entra
   na posicao do minimo de A.
2. Transforma as duas posicoes em rotacoes **com sinal**: positivo e `ra`/`rb`,
   negativo e `rra`/`rrb`, sempre pelo lado mais curto.
3. Calcula o custo:
   * mesmo sinal nas duas pilhas: `max(|rot_a|, |rot_b|)`, porque `rr` e `rrr`
     movem as duas de uma vez;
   * sinais diferentes: `|rot_a| + |rot_b|`.
4. Executa o mais barato e da `pa`.

No fim, uma rotacao pelo lado mais curto poe o minimo no topo.

Detalhe de desempenho: como o custo nunca e menor que a propria rotacao de B, um
candidato cuja rotacao de B ja seja maior ou igual ao melhor custo achado nao
pode ganhar, e e pulado sem calcular mais nada. Isso **nao muda uma virgula da
saida**, so acelera o programa (5000 numeros caiu de 58.8s para 2.8s).

### Qual algoritmo em cada faixa

```text
n <= 5                    -> sort_small
desordem <  0.20          -> sort_insertion   (O(n^2))
0.20 <= desordem < 0.50   -> sort_chunk       (O(n*sqrt(n)))
desordem >= 0.50          -> sort_greedy      (O(n log n) medido)
```

Os cortes 0.20 e 0.50 sao os do subject, nao sao escolha minha.

### Por que cada um

**Desordem baixa.** Menos de um quinto dos pares invertidos significa que existe
uma sequencia crescente longa. O `sort_insertion` mantem essa sequencia parada e
so remexe o que atrapalha. Numa lista de 200 valores com 4 trocas, ele resolve
em 586 operacoes; o radix gastaria 2468 na mesma entrada.

**Desordem media.** Ainda tem ordem local aproveitavel, mas reinserir um por um
sem escolher fica caro. Os chunks limitam o trabalho em O(n*sqrt(n)).

**Desordem alta.** Nao tem estrutura para aproveitar. O `sort_greedy` joga tudo
para B numa varredura e reconstroi com o motor de custo.

A varredura funciona assim: mantem em A o terco mais alto dos indices que ainda
estao la (usando `ra`), manda o resto para B, e o terco mais baixo leva um `rb`
para afundar. Cada varredura tira uns dois tercos, entao sao O(log n)
varreduras e O(n) operacoes no total da distribuicao.

### Como as entradas ja ordenadas sao detectadas

Em `main.c`, antes de qualquer coisa: `if (!stack_is_sorted(stack_a))`. Se ja
estiver ordenada, nenhuma estrategia e chamada e nada e impresso. Zero
operacoes, confirmado no teste.

Alem disso, `sort_insertion` faz uma varredura de leitura para achar a **ultima**
posicao fora de lugar e para o laco ali. Uma lista de 500 valores com dois
elementos trocados perto do inicio nao gasta 500 rotacoes.

### O estado inicial influencia a escolha?

Sim, e so ele. A desordem e medida uma vez, antes de qualquer operacao, como o
subject exige. Depois disso a estrategia nao muda no meio do caminho.

### Efeito no numero de operacoes

Para 100 e 500 numeros embaralhados de verdade, a desordem fica em volta de
0.50, entao na pratica caem `sort_chunk` ou `sort_greedy` mais ou menos meio a
meio. Medindo os dois caminhos separadamente em 60 execucoes de cada:

| n | metodo | execucoes | minimo | maximo | media |
|---:|---|---:|---:|---:|---:|
| 100 | chunk | 32 | 575 | 677 | 633 |
| 100 | custo | 28 | 521 | 613 | 565 |
| 500 | chunk | 30 | 4236 | 4921 | 4593 |
| 500 | custo | 30 | 3777 | 4352 | 4014 |

Os dois caminhos ficam abaixo dos limites de "excelente" (700 e 5500). Por isso
o padrao e excelente independente de qual dos dois for sorteado.

### Sobre a classe do regime de desordem alta

Sendo honesto: o pior caso teorico de uma reinsercao e O(n) rotacoes, o que
daria O(n^2) no papel. O que segura o custo em `n log n` e escolher sempre o
candidato globalmente mais barato. A medicao:

Medido isolando as execucoes que caem nesse regime (sementes 5000 a 5039):

| n | execucoes | operacoes (media) | n * log2(n) | razao |
|---:|---:|---:|---:|---:|
| 100 | 16 | 562 | 664 | 0.85 |
| 500 | 14 | 4094 | 4483 | 0.91 |
| 1000 | 15 | 9748 | 9966 | 0.98 |

A razao sobe devagar, de 0.85 para 0.98 enquanto n vai de 100 a 1000, e fica
abaixo de 1 nos tres tamanhos. Isso sustenta o alvo O(n log n) do regime na
pratica. Esta declarado como **medido**, nao como pior caso provado. Quem quiser
uma garantia O(n log n) fechada tem o `--complex` (radix), onde o total e uma
funcao exata de n.

Para comparacao, o metodo de chunks medido do mesmo jeito da razoes 0.94, 1.05 e
1.07 nos mesmos tamanhos: ele cresce mais rapido, como se espera de
O(n*sqrt(n)).

---

## 11. Bonus

O bonus e o programa `checker`, gerado por `make bonus`.

### Como ele le as instrucoes

`checker_read_line` le da entrada padrao **um byte de cada vez** com `read`, ate
achar `\n` ou o fim da entrada. Um byte por vez porque o subject proibe variavel
global e um buffer persistente exigiria uma. O custo e irrelevante para o
tamanho das instrucoes.

Quando a entrada acaba sem `\n` no final, a ultima linha ainda e executada. Se
acabar logo depois de um `\n`, nao inventa uma linha vazia.

O retorno e o tamanho da linha, ou -1 quando nao ha mais nada para ler.

### Como diferencia instrucao valida de invalida

Compara o texto com os 11 nomes usando `ft_strncmp` com o tamanho **do nome mais
o terminador**. Isso e o que faz `rra` nao passar por `rr`: comparando 3
caracteres de `"rr"`, o terceiro caractere de `"rra"` e `a` e o de `"rr"` e o
terminador, entao da diferente.

E `Error` quando:

* o nome nao existe (`zz`, `SA`);
* a linha esta vazia (linha em branco no meio);
* a linha tem qualquer coisa a mais (`sa ` com espaco no fim);
* a linha e longa demais.

Nesses casos libera as duas pilhas, escreve `Error\n` no stderr e sai com 1. Nada
vai para a saida padrao.

### Como executa sem imprimir

Usa **as mesmas funcoes** `sa`, `pb`, `rr` etc. do push_swap. O que muda e um
campo: `opt.is_checker = 1`. O `op_log` continua contando, mas retorna antes do
`write`.

Foi assim para nao duplicar as operacoes nem o parser. O checker reaproveita
`ft_split`, `ft_isnumber`, `ft_atol`, a deteccao de duplicata, os limites de int
e a mensagem de erro. O mesmo campo tambem faz o parser recusar as flags de
estrategia, porque o checker nao ordena nada.

### Como decide entre OK e KO

```text
se (pilha B vazia) e (pilha A ordenada) -> OK
senao                                   -> KO
```

### Por que B precisa terminar vazia

Porque a tarefa e ordenar A. Se sobrou valor em B, aquele valor simplesmente nao
esta na resposta. Uma sequencia como `pb` sozinha em `2 1` deixa A com um unico
elemento — "ordenada" no sentido literal, mas errada. Sem o teste de B, isso
passaria como OK.

### Conferencia contra o oficial

O `checker` foi comparado com o `checker_linux` fornecido pela 42 em sequencias
corretas e em sequencias corrompidas de proposito (um `sa` colado no fim). As
duas respostas bateram em todos os casos testados.

---

## 12. Como testar

Todos os comandos abaixo foram executados neste projeto.

### Compilar

```sh
make
make bonus
make re
make clean
make fclean
```

### Executar na mao

```sh
./push_swap 4 67 3 87 23
./push_swap "4 67 3 87 23"
./push_swap --simple 5 4 3 2 1
./push_swap --medium 5 4 3 2 1
./push_swap --complex 5 4 3 2 1
./push_swap --adaptive 5 4 3 2 1
```

### Ver o benchmark

```sh
ARG="4 67 3 87 23"
./push_swap --bench $ARG
./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
```

### Usar o checker

```sh
ARG="3 2 1"
./push_swap $ARG | ./checker_linux $ARG
./push_swap $ARG | ./checker $ARG
```

### Cem numeros

```sh
ARG=$(shuf -i 0-9999 -n 100 | tr '\n' ' ')
./push_swap $ARG | wc -l
./push_swap $ARG | ./checker_linux $ARG
```

### Quinhentos numeros

```sh
shuf -i 0-9999 -n 500 > args.txt
./push_swap $(cat args.txt) | wc -l
./push_swap $(cat args.txt) | ./checker_linux $(cat args.txt)
```

### Entradas invalidas

```sh
./push_swap 0 one 2 3
./push_swap 3 2 3
./push_swap 2147483648
./push_swap ""
./push_swap --unknown 3 2 1
./push_swap
```

As cinco primeiras escrevem `Error` no stderr. A ultima nao escreve nada.

### Rodar o tester

```sh
chmod +x tester.sh
./tester.sh
./tester.sh --quick
./tester.sh --invalid
./tester.sh --performance
./tester.sh --stress
./tester.sh --bonus
./tester.sh --valgrind
./tester.sh --all
./tester.sh --seed 1234 --no-color
```

O tester compila sozinho, escolhe o melhor checker disponivel (`checker_linux`,
`checker_Mac`, o `./checker` do bonus ou uma referencia interna em awk), gera
numeros unicos sem depender do `shuf` e sai com codigo diferente de zero se
alguma checagem falhar. Ele nao apaga arquivos do projeto nem instala nada.

### Stress test

```sh
./tester.sh --stress
./tester.sh --stress --seed 99
```

### Valgrind

```sh
ARG=$(shuf -i 0-9999 -n 200 | tr '\n' ' ')
valgrind -q --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all \
	./push_swap $ARG > /dev/null
valgrind -q --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all \
	./push_swap 1 2 two 3
./push_swap $ARG > ops.txt
valgrind -q --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all \
	./checker $ARG < ops.txt
```

### Norminette

```sh
norminette main.c checker_bonus.c includes srcs
```

Se a norminette estiver instalada via pip no usuario:

```sh
python3 -m norminette main.c checker_bonus.c includes srcs
```

### Testar o bonus

```sh
make bonus
ARG="3 2 1"; ./push_swap $ARG | ./checker $ARG
printf 'rra\npb\nsa\nrra\npa\n' | ./checker 3 2 1 0
printf 'sa\nrra\npb\n'          | ./checker 3 2 1 0
printf 'sa\nzz\n'               | ./checker 3 2 1
printf ''                       | ./checker 1 2 3
./checker 3 2 one 0
./checker
```

---

## 13. Resultados antes e depois

Ambiente: Windows 10 com WSL2 Ubuntu, `cc` (gcc), valgrind 3.x, norminette
3.3.59 via `python3 -m norminette`, checker oficial `checker_linux`.

### Problemas encontrados

1. O modo adaptativo mandava desordem alta para o radix, que gasta sempre 1084
   operacoes em 100 numeros. Isso derrubava o padrao do nivel "excelente".
2. A devolucao de B para A da estrategia de chunks pegava sempre o maior e
   girava ate ele. Custava cerca de 3200 das 5995 operacoes em 500 numeros.
3. A distribuicao dos chunks so girava com `ra`, nunca com `rra`, pagando o
   caminho longo em metade dos casos.
4. A largura da janela do chunk (`sqrt(n) * 3 / 2`) nao tinha sido medida.
5. `--simple` era selection sort: gastava o mesmo em entrada aleatoria e em
   entrada quase ordenada. Nao servia para o regime de desordem baixa.
6. `ft_lstnew` podia devolver `NULL` e o numero era descartado em silencio; o
   programa ordenaria uma pilha incompleta.
7. `ft_split` podia devolver `NULL` e o ponteiro era usado sem teste.
8. `./push_swap --bench` sem numero nenhum imprimia o cabecalho do bench.
9. `ft_strncmp(modo, "complex", 7)` comparava um caractere a menos.
10. `ft_putdouble_fd` truncava em vez de arredondar.
11. `srcs/utils/stack_utils/stack_print.c` era codigo morto.
12. O campo `count_only` da struct nunca era escrito.
13. O `Makefile` nao tinha `bonus`, nao dependia dos headers e mantinha `-g`.
14. O bonus nao existia.

### Antes das alteracoes

20 execucoes por configuracao, entradas aleatorias, todas conferidas com o
`checker_linux`:

| n | modo | minimo | maximo | media |
|---:|---|---:|---:|---:|
| 100 | padrao | 623 | 1084 | 938 |
| 100 | `--simple` | 1235 | 1620 | 1449 |
| 100 | `--medium` | 629 | 695 | 660 |
| 100 | `--complex` | 1084 | 1084 | 1084 |
| 500 | padrao | 5888 | 6784 | 6464 |
| 500 | `--simple` | 30908 | 33939 | 32676 |
| 500 | `--medium` | 5861 | 6194 | 5995 |
| 500 | `--complex` | 6784 | 6784 | 6784 |

Padrao em 100 numeros: media 938, maximo 1084. Nivel **bom**, nao excelente.
Padrao em 500 numeros: media 6464, maximo 6784. Nivel **bom**, nao excelente.

### Depois das alteracoes

100 execucoes por configuracao, sementes 2026 a 2125, todas conferidas com o
`checker_linux`, zero falhas:

| n | modo | minimo | maximo | media | nivel |
|---:|---|---:|---:|---:|---|
| 100 | padrao | 530 | 676 | 599 | **excelente** |
| 100 | `--simple` | 1241 | 1605 | 1443 | minimo |
| 100 | `--medium` | 566 | 682 | 631 | **excelente** |
| 100 | `--complex` | 1084 | 1084 | 1084 | bom |
| 500 | padrao | 3748 | 5006 | 4312 | **excelente** |
| 500 | `--simple` | 29410 | 35026 | 32130 | quadratico, esperado |
| 500 | `--medium` | 4244 | 5031 | 4645 | **excelente** |
| 500 | `--complex` | 6784 | 6784 | 6784 | bom |

Limites do subject: 100 numeros -> menos de 700 e excelente; 500 numeros ->
menos de 5500 e excelente.

O comportamento padrao do programa (adaptativo) fica em **excelente nos dois
tamanhos, inclusive no pior caso das 100 execucoes**.

O `--simple` em 500 numeros passa dos 12000 de proposito: e a estrategia
quadratica que o subject pede que exista para comparacao. O limite de
desempenho e cobrado do comportamento padrao.

### O teste das 1084 operacoes

Reproduzido e explicado. `./push_swap --complex` com 100 numeros devolve
**exatamente 1084** operacoes, sempre, para qualquer permutacao:

```text
n=100 execucao 1 : --complex -> 1084 operacoes
n=100 execucao 2 : --complex -> 1084 operacoes
n=100 execucao 3 : --complex -> 1084 operacoes
n=500 execucao 1 : --complex -> 6784 operacoes
n=500 execucao 2 : --complex -> 6784 operacoes
n=500 execucao 3 : --complex -> 6784 operacoes
```

Causa: o radix nao e sensivel a ordem da entrada. O total e
`bits * n + soma dos zeros de cada bit`, que so depende de n (conta completa na
secao 8). A falha real era o adaptativo escolher o radix para desordem alta, que
e justamente onde caem as listas embaralhadas de verdade. Corrigido trocando o
metodo do regime, sem alterar o algoritmo do radix.

### Permutacoes exaustivas

Todas as permutacoes de 2 a 5 elementos, nas 5 formas de chamar o programa
(padrao, `--simple`, `--medium`, `--complex`, `--adaptive`), conferidas com o
`checker_linux`:

| n | permutacoes | por modo | pior caso | falhas |
|---:|---:|---:|---:|---:|
| 2 | 2 | 2 | 1 | 0 |
| 3 | 6 | 6 | 2 | 0 |
| 4 | 24 | 24 | 6 | 0 |
| 5 | 120 | 120 | 10 | 0 |

Total: 760 execucoes, 0 falhas.

### Entradas especiais (200 valores)

| Entrada | padrao | `--simple` | `--medium` | `--complex` |
|---|---:|---:|---:|---:|
| ja ordenada | 0 | 0 | 0 | 0 |
| ordem inversa | 824 | 599 | 923 | 2468 |
| quase ordenada (4 trocas) | 586 | 586 | 945 | 2468 |

Entrada ja ordenada imprime zero operacoes em todos os modos.

### Tamanhos grandes

| n | operacoes (padrao) | tempo antes | tempo depois | checker |
|---:|---:|---:|---:|---|
| 1000 | 11319 | 0.29s | 0.07s | OK |
| 2000 | 24322 | 3.09s | 0.31s | OK |
| 5000 | 83086 | 58.77s | 2.76s | OK |

A poda do motor de custo nao muda a sequencia gerada, so o tempo de calculo.

### Norminette

```text
python3 -m norminette main.c checker_bonus.c includes srcs
```

Sem nenhum erro. Todos os arquivos `.c` e `.h`, incluindo os do bonus.

### Verificacoes de memoria

**Valgrind** (`-q --leak-check=full --show-leak-kinds=all
--errors-for-leak-kinds=all --error-exitcode=99`), tudo limpo, zero bytes
perdidos e zero erros:

* push_swap nos 4 modos com 200 numeros;
* push_swap com `--bench`;
* push_swap com entrada ja ordenada;
* push_swap sem argumento;
* push_swap com letra, com duplicata, com valor fora do int, com string vazia e
  com flag desconhecida;
* checker com sequencia valida;
* checker com instrucao invalida;
* checker com argumento duplicado.

**AddressSanitizer + UndefinedBehaviorSanitizer**: compilacao separada dos dois
binarios com `-fsanitize=address,undefined`. Executados nos 4 modos com 300
numeros, em todos os caminhos de erro do parser, e no checker com sequencia
valida, instrucao invalida e linha de 500 caracteres. Nenhum relatorio.

**Falha de alocacao injetada**: biblioteca `LD_PRELOAD` que faz o `malloc`
falhar na N-esima chamada. Varridos os pontos 1 a 60 nos dois binarios: nenhuma
falha de segmentacao, nenhum abort. Todos os pontos terminaram com `Error` no
stderr, saida padrao vazia e codigo de saida 1.

### Tester completo

```text
./tester.sh --all
passed : 151
failed : 0
skipped: 0
```

### Limitacoes reais

1. O alvo O(n log n) do regime de desordem alta do adaptativo esta declarado
   como **medido**, nao como pior caso provado. O pior caso teorico de uma
   reinsercao e O(n), o que daria O(n^2). A tabela de razoes na secao 10 e o
   argumento pratico. Quem precisa de garantia fechada usa `--complex`.
2. Nao consegui rodar valgrind **junto com** a injecao de falha de malloc: o
   `LD_PRELOAD` faz o proprio valgrind falhar na inicializacao. As duas
   verificacoes foram feitas separadamente.
3. Nao existe `checker_Mac` neste ambiente, so `checker_linux`. O tester detecta
   os dois, mas so o de Linux foi realmente exercitado.
4. O tempo de CPU do motor de custo cresce mais rapido que o numero de operacoes
   (2.8s para 5000 numeros). Isso nao afeta o modelo de complexidade do subject,
   que conta operacoes, mas vale saber antes de rodar stress com dezenas de
   milhares de valores.
5. Toda a compilacao e todos os testes rodaram em Linux dentro do WSL2. O
   projeto nao foi compilado em macOS.

---

## 14. Resumo das correcoes

### Bugs corrigidos

* `ft_lstnew` retornando `NULL` fazia o numero ser descartado em silencio e o
  programa ordenava uma pilha incompleta.
* `ft_split` retornando `NULL` era usado sem teste.
* `./push_swap --bench` sem numero nenhum imprimia o cabecalho do bench.
* `ft_strncmp(modo, "complex", 7)` comparava um caractere a menos.
* `ft_putdouble_fd` truncava a porcentagem em vez de arredondar.
* `stack_assign_index` era chamada duas vezes no caminho do radix.
* O radix rodava todas as passagens mesmo depois de a pilha ficar ordenada.

### Melhorias de desempenho

* Padrao em 100 numeros: media de 938 para 599, maximo de 1084 para 676.
* Padrao em 500 numeros: media de 6464 para 4312, maximo de 6784 para 5006.
* `--medium` em 500 numeros: media de 5995 para 4645.
* `--simple` deixou de ser cego ao estado da entrada: 200 valores quase
  ordenados saem em 586 operacoes.
* Devolucao de B para A unificada no motor de custo, com `rr` e `rrr` quando as
  duas pilhas giram para o mesmo lado.
* Distribuicao dos chunks escolhendo o lado mais curto entre `ra` e `rra`.
* Largura da janela do chunk medida entre 15 alternativas.
* Poda no motor de custo, sem alterar a saida: 5000 numeros de 58.8s para 2.8s.

### Melhorias de seguranca

* Todo caminho de falha de alocacao termina em `Error` limpo, sem vazamento e
  sem crash, verificado com injecao de falha nos 60 primeiros mallocs.
* Zero vazamentos e zero erros no valgrind em todos os caminhos, inclusive os de
  erro.
* Limpo no AddressSanitizer e no UndefinedBehaviorSanitizer.
* Codigo morto removido (`stack_print.c` e o campo `count_only`).

### Melhorias no parser

* Rejeita `12abc`, `1.0`, `++1`, `--1`, `+-1`, sinal sozinho, string vazia,
  string so de espacos e tabulacao.
* Aceita `INT_MAX` e `INT_MIN`, rejeita `INT_MAX + 1`, `INT_MIN - 1` e numeros
  com dezenas de digitos, sem comportamento indefinido no acumulador.
* Duplicatas detectadas dentro do mesmo argumento e entre argumentos diferentes.
* Aceita espacos extras, argumento unico com varios numeros e mistura dos dois
  formatos.
* Flags de estrategia recusadas no checker.

### Melhorias no Makefile

* Regra `bonus` gerando `./checker`.
* Objetos dependendo dos headers.
* `-g` removida.
* `.PHONY` com todas as regras.
* Sem relink em `make` e em `make bonus`.

### Arquivos adicionados

`srcs/sort/sort_cost.c`, `srcs/sort/sort_move.c`, `srcs/sort/sort_insertion.c`,
`srcs/sort/sort_greedy.c`, `checker_bonus.c`,
`srcs/checker/checker_exec_bonus.c`, `srcs/checker/checker_read_bonus.c`,
`includes/checker_bonus.h`, `PROJECT_REVIEW.md`.

### Bonus implementado

Programa `checker` completo: mesmo parser, mesmas operacoes, leitura da entrada
padrao com `read`, execucao silenciosa, `OK` / `KO` / `Error`, sem vazamento,
compilado por `make bonus`, com as respostas conferidas contra o
`checker_linux`.

### Testes realizados

* 760 execucoes exaustivas (permutacoes de 2 a 5, 5 modos), 0 falhas.
* 800 execucoes de desempenho (100 e 500 numeros, 4 modos, 100 cada), 0 falhas.
* 160 execucoes de stress com tamanhos de 1 a 500 alternando os modos.
* 25 checagens de argumento e erro (`./tester.sh --invalid`).
* 37 checagens do checker do bonus, incluindo a comparacao com o
  `checker_linux` (`./tester.sh --bonus`).
* 14 execucoes sob valgrind (`./tester.sh --valgrind`).
* Sanitizers nos dois binarios.
* 120 pontos de injecao de falha de malloc.
* `./tester.sh --all`: 151 checagens, 0 falhas.
