*This project has been created as part of the 42 curriculum by marcde-c.*

# push_swap

Programa em C que recebe uma lista de inteiros e imprime, na saida padrao,
a sequencia de operacoes que ordena esses numeros em ordem crescente usando
duas stacks (`a` e `b`).

## Regras (resumo do subject)

- A stack `a` comeca com os numeros recebidos como argumentos
  (o primeiro argumento e o topo). A stack `b` comeca vazia.
- So as operacoes listadas abaixo podem mexer nas stacks.
- Saida: uma operacao por linha, nada alem disso.
- Erro: imprime `Error` na stderr e encerra com status 1.
- Entradas invalidas: nao inteiros, overflow/underflow de int,
  valores duplicados, argumento vazio, flag desconhecida.
- Sem argumentos: o programa nao imprime nada.
- Funcoes externas permitidas: `read`, `write`, `malloc`, `free`, `exit`.

## Operacoes

| Operacao        | Efeito                                              |
| --------------- | --------------------------------------------------- |
| `sa` `sb` `ss`  | troca os dois primeiros elementos (a, b, ambas)     |
| `pa` `pb`       | move o topo de uma stack pro topo da outra          |
| `ra` `rb` `rr`  | rotaciona pra cima: o primeiro vira o ultimo        |
| `rra` `rrb` `rrr` | rotaciona pra baixo: o ultimo vira o primeiro     |

As versoes duplas (`ss`, `rr`, `rrr`) executam as duas stacks de uma vez e
contam como uma unica operacao na saida.

## Estrutura

```
includes/    push_swap.h (structs, enum de estrategia, prototipos)
src/         main.c, init.c, error.c, free.c
stack/       criacao da lista ligada e utilitarios (size, is_sorted)
operations/  as 11 operacoes do subject
parsing/     validacao de flag, conversao dos argumentos, duplicados
utils/       ft_atol_safe (conversao com protecao de overflow), indexacao
sort/        sort_small, sort_simple, sort_medium (+ arquivos futuros)
metrics/     disorder.c (etapa futura)
bench/       modo --bench (etapa futura)
bonus/       checker (etapa futura)
```

## Compilar e usar

```
make
./push_swap 4 67 3 87 23
./push_swap --simple 5 4 3 2 1
./push_swap --medium 42 -7 130 5 8 1
```

Flags de estrategia: `--simple`, `--medium`, `--complex`, `--adaptive`.
`--adaptive` e o padrao quando nenhuma flag e passada. Como o algoritmo
complexo e o adaptativo ainda nao foram implementados, essas duas flags
caem provisoriamente no `sort_medium`.

## Conferir a saida

Contar operacoes:

```
ARG="4 67 3 87 23"; ./push_swap $ARG | wc -l
```

Validar com o checker oficial da intra (o checker bonus proprio ainda nao
foi implementado):

```
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker_linux $ARG
```

## Estrategias implementadas

- **sort_small** (ate 3 elementos): funciona como uma tabela — cada ordem
  possivel dos tres valores tem uma jogada pronta, no maximo 2 operacoes.
- **sort_simple** (`--simple`, O(n^2)): selecao por extracao do minimo.
  Acha o menor valor, gira pelo caminho mais curto ate o topo, manda pra
  `b`, repete ate sobrar so o maior em `a`; no final devolve tudo com `pa`.
- **sort_medium** (`--medium`, O(n*sqrt(n))): primeiro cada numero recebe
  um indice (posicao que teria na ordem crescente), entao valores negativos
  ou muito distantes nao importam. Os indices sao enviados pra `b` em
  faixas de tamanho ~2*sqrt(n); a metade baixa de cada faixa desce com `rb`
  pra deixar os indices maiores perto do topo. Na volta, puxa sempre o
  maior indice de `b` pelo caminho de rotacao mais curto.

Contagem de operacoes medida (10 execucoes aleatorias por tamanho,
valores entre -100000 e 100000):

| n   | sort_medium (mediana) | referencia do subject       |
| --- | --------------------- | --------------------------- |
| 100 | ~642                  | < 700 = excelente           |
| 500 | ~5768                 | < 8000 = bom, < 5500 = exc. |

Na mesma entrada de 100 numeros: `--simple` ~1369 ops, `--medium` ~665 ops.

## Status atual

Implementado ate o **sort_medium**:

- parsing completo (flags, overflow, duplicados, argumento vazio);
- as 11 operacoes;
- sort_small, sort_simple (O(n^2)) e sort_medium (O(n*sqrt(n)));
- sem leaks (valgrind limpo nos casos normais e de erro);
- norminette OK em todos os arquivos implementados.

## Proximos passos

- `metrics/disorder.c`: metrica de desordem (0 a 1) exigida pelo subject;
- `sort_complex`: algoritmo O(n log n) (radix por bits dos indices);
- `sort_adaptive`: escolha de estrategia pela desordem medida;
- modo `--bench` (saida na stderr com desordem, estrategia e contagens);
- checker proprio (bonus, so depois do mandatorio perfeito);
- README: secao de contribuicao dos dois integrantes do grupo.

## Resources

- Subject oficial do push_swap (v1.1) — regras, operacoes e benchmarks.
- Material classico sobre Big-O e sort com duas stacks (chunk sort).
- Uso de IA: o projeto esta sendo desenvolvido em par com Claude Code
  (planejamento, geracao inicial de codigo, revisao e testes). Todo o
  codigo e revisado, testado e explicado passo a passo para estudo, e a
  dupla e responsavel por entender e defender cada parte na avaliacao.
