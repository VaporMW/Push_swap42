/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_create.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 by marcde-c                 #+#    #+#             */
/*   Updated: 2026/07/07 by marcde-c                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Este arquivo tem DUAS funcoes, e as duas trabalham juntas pra
** construir a lista ligada (a nossa "stack") pedaco por pedaco:
**
** - stack_new: cria UM no novo (um elo da corrente), com malloc.
** - stack_add_back: pega esse elo novo e prende ele no FINAL da
**   corrente que ja existe.
**
** Por que separar em duas funcoes em vez de uma so que "cria e ja
** encaixa"? Porque sao duas responsabilidades diferentes: uma sabe
** "como nasce um no" (aloca memoria, preenche os campos), a outra
** sabe "como encaixar um no que ja existe numa lista". Se um dia
** precisarmos criar um no e usar ele de outro jeito (por exemplo,
** encaixar no INICIO da lista, nao no final), reaproveitamos
** stack_new sem precisar reescrever a parte de alocacao.
*/

#include "push_swap.h"

/*
** t_stack *stack_new(int value)
**
** Por que o retorno e "t_stack *" (um ponteiro) e nao a struct
** inteira?
**   Quem chama essa funcao precisa continuar enxergando o MESMO no
**   depois, pra poder ligar ele a outros nos (via "->next"). Se a
**   funcao devolvesse "t_stack" (a struct inteira, por valor), ela
**   devolveria uma COPIA, e o pedaco de memoria alocado com malloc
**   aqui dentro ficaria "orfao" (sem ninguem apontando pra ele) --
**   um memory leak na certa. Devolvendo o ponteiro, devolvemos o
**   "endereco de onde o no mora", que e exatamente o que se precisa
**   pra montar uma lista ligada.
**
** Por que o parametro e "int value" (por valor, sem ponteiro)?
**   Porque um int e pequeno e simples -- nao tem motivo pra "emprestar
**   o endereco dele", basta entregar uma copia do numero. E a
**   diferenca entre te mandar o numero de uma casa escrito num
**   papel (por valor) ou te mandar o endereco de verdade da casa
**   (por ponteiro): pra um numero simples como esse, o papel resolve.
*/
t_stack	*stack_new(int value)
{
	t_stack	*node;

	node = malloc(sizeof(t_stack));
	/*
	** malloc "aluga" um pedaco de memoria do tamanho certo pra
	** guardar uma t_stack (value + index + next). Pensa nisso como
	** pedir uma caixa vazia do tamanho exato que voce precisa antes
	** de guardar algo dentro dela.
	**
	** sizeof(t_stack) calcula automaticamente esse tamanho -- assim,
	** se um dia a struct ganhar mais um campo no header, essa linha
	** nao precisa mudar, o C recalcula sozinho.
	*/
	if (node == NULL)
		ft_error();
	/*
	** malloc pode falhar (por exemplo, se o computador estiver sem
	** memoria disponivel) e, quando isso acontece, ele devolve NULL
	** em vez do endereco de uma caixa de verdade. Se a gente
	** ignorasse isso e tentasse usar "node->value" mesmo com node
	** sendo NULL, o programa quebraria com segmentation fault --
	** que e proibido pelo Norm da 42. Por isso checamos e chamamos
	** ft_error(), que ja sabemos que imprime "Error\n" e encerra o
	** programa com seguranca.
	*/
	node->value = value;
	/*
	** Guardamos o numero que essa funcao recebeu dentro do campo
	** "value" do no recem-criado.
	*/
	node->index = 0;
	/*
	** index comeca em 0 porque ainda nao sabemos a posicao relativa
	** desse numero dentro da stack ordenada -- isso so vai ser
	** calculado mais pra frente, na etapa de "indexing" do projeto
	** (quando formos preparar as stacks pros algoritmos de sort mais
	** avancados). Por enquanto, 0 e so um valor neutro, previsivel.
	*/
	node->next = NULL;
	/*
	** next comeca em NULL porque esse no acabou de nascer e ainda
	** nao esta ligado a ninguem. E como um vagao de trem novinho,
	** ainda fora dos trilhos: ele so vai apontar pro proximo vagao
	** quando alguem (a funcao stack_add_back, por exemplo) o
	** encaixar na composicao.
	*/
	return (node);
	/*
	** Devolvemos o endereco desse no novo pra quem chamou a funcao
	** poder guardar ele em algum lugar (por exemplo, passar pra
	** stack_add_back logo em seguida).
	*/
}

/*
** void stack_add_back(t_stack **stack, t_stack *new_node)
**
** Por que "t_stack **stack" (ponteiro pra ponteiro) aqui de novo,
** igual explicamos em ft_free_stack?
**   Porque, se a stack estiver vazia (*stack == NULL), essa funcao
**   precisa conseguir MUDAR o ponteiro original pra apontar pro
**   no novo -- e isso so e possivel se recebermos o endereco desse
**   ponteiro, nao uma copia dele. Sem o ponteiro duplo, a funcao ate
**   conseguiria "pensar" que a lista tem um elemento agora, mas essa
**   informacao morreria junto com a funcao, e quem chamou continuaria
**   vendo a stack como vazia.
**
** Por que "t_stack *new_node" (ponteiro simples) pro segundo
** parametro?
**   Porque aqui a funcao so precisa LER e usar o no que ja foi
**   criado (por stack_new, por exemplo) pra encaixa-lo em algum
**   lugar -- ela nao precisa trocar o ponteiro que o chamador tem
**   pra esse no, so precisa saber onde ele esta.
*/
void	stack_add_back(t_stack **stack, t_stack *new_node)
{
	t_stack	*last;

	new_node->next = NULL;
	/*
	** Garantimos que o no novo termina a corrente (next = NULL),
	** mesmo que ele ja tenha vindo assim de stack_new. E uma trava
	** de seguranca: se no futuro alguem usar essa funcao com um no
	** que por engano ja tinha um "next" apontando pra outro lugar,
	** essa linha evita que a gente acidentalmente prenda um pedaco
	** de lista errado no meio da nossa stack.
	*/
	if (*stack == NULL)
	{
		*stack = new_node;
		/*
		** Se a stack ainda esta vazia, o no novo vira o PRIMEIRO
		** (e unico, por enquanto) elo da corrente -- que tambem e o
		** topo da stack, ja que e o primeiro a ser inserido.
		*/
		return ;
	}
	last = *stack;
	/*
	** Comecamos a andar pela lista a partir do primeiro no.
	*/
	while (last->next != NULL)
		last = last->next;
	/*
	** Continuamos andando enquanto o no atual tiver um "proximo".
	** Quando "last->next" finalmente for NULL, achamos o ULTIMO
	** elo da corrente -- e como caminhar vagao por vagao de um trem
	** ate chegar no ultimo, que e reconhecivel porque nao tem mais
	** nenhum vagao grudado atras dele.
	*/
	last->next = new_node;
	/*
	** Prendemos o no novo depois do ultimo elo que encontramos,
	** fazendo ele virar o novo fim da corrente.
	*/
}

/*
** ============================================================
** COMO TESTAR ESTE ARQUIVO (stack_create.c)
** ============================================================
** stack_new chama ft_error se o malloc falhar, entao o comando de
** compilacao precisa incluir error.c tambem:
**
**   cc -Wall -Wextra -Werror -Iincludes src/error.c \
**      stack/stack_create.c teste.c -o teste
**
** ---------- TESTE 1: stack_new preenche os campos certinho -------
**
** int main(void)
** {
**     t_stack *no;
**
**     no = stack_new(42);
**     if (no->value == 42 && no->index == 0 && no->next == NULL)
**         write(1, "OK: no criado com os valores certos\n", 37);
**     else
**         write(1, "FALHOU\n", 7);
**     free(no);
**     return (0);
** }
**
** ---------- TESTE 2: add_back numa lista vazia vira a cabeca -----
**
** int main(void)
** {
**     t_stack *lista;
**
**     lista = NULL;
**     stack_add_back(&lista, stack_new(7));
**     if (lista != NULL && lista->value == 7)
**         write(1, "OK: primeiro no virou a cabeca\n", 32);
**     else
**         write(1, "FALHOU\n", 7);
**     free(lista);
**     return (0);
** }
**
** ---------- TESTE 3: a ordem de insercao e preservada -------------
** (o primeiro valor inserido continua sendo o topo/cabeca, que e
** exatamente a regra do subject: "o primeiro argumento e o topo")
**
** int main(void)
** {
**     t_stack *lista;
**
**     lista = NULL;
**     stack_add_back(&lista, stack_new(1));
**     stack_add_back(&lista, stack_new(2));
**     stack_add_back(&lista, stack_new(3));
**     if (lista->value == 1 && lista->next->value == 2
**         && lista->next->next->value == 3)
**         write(1, "OK: ordem 1 -> 2 -> 3 preservada\n", 34);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
**
** (Testado de verdade via WSL/gcc durante o desenvolvimento: os
** 3 cenarios acima se comportaram exatamente como descrito.)
** ============================================================
*/
