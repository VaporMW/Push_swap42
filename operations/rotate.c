/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 by marcde-c                 #+#    #+#             */
/*   Updated: 2026/07/07 by marcde-c                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Este arquivo tem TRES funcoes: ra, rb e rr.
**
** - ra: "gira" a stack a pra cima -- o primeiro elemento (topo) vira
**   o ultimo.
** - rb: mesma coisa, na stack b.
** - rr: ra e rb ao mesmo tempo, imprimindo so "rr" (mesma ideia de
**   ss, que ja explicamos em swap.c: reaproveitar a logica das
**   funcoes atomicas com print = 0, e imprimir o nome combinado uma
**   unica vez).
**
** Uma observacao importante sobre desempenho, ja que o subject pede
** pra pensar em complexidade (Big-O): como nossa stack e uma lista
** ligada SIMPLES (cada no so aponta pro "next", nao existe um
** ponteiro direto pro ultimo elemento nem um ponteiro "prev"),
** encontrar o ultimo no de ra exige percorrer a lista inteira -- um
** custo O(n) em C por tras dos panos. Isso e diferente do que o
** subject pede pra medir: "VI.3.1" deixa claro que a complexidade
** que importa pro projeto e a quantidade de OPERACOES Push_swap
** geradas (quantos "ra", "sa", etc. aparecem na saida), nao o custo
** interno em C de cada uma. Ou seja: ra() custar O(n) por dentro nao
** atrapalha em nada a gente atingir uma estrategia O(n log n) la na
** frente, porque o que conta pro subject e QUANTAS vezes chamamos
** ra/rb/sa/etc, nao quanto tempo de CPU cada chamada individual gasta.
*/

#include "push_swap.h"

/*
** void ra(t_stack **a, int print)
**
** Por que "t_stack **a"?
**   Porque o topo da lista muda (o segundo elemento vira o
**   primeiro), entao, como em sa(), precisamos poder alterar o
**   ponteiro "*a" de fora -- so um ponteiro pra ponteiro permite
**   isso.
*/
void	ra(t_stack **a, int print)
{
	t_stack	*first;
	t_stack	*last;

	if (*a == NULL || (*a)->next == NULL)
		return ;
	/*
	** "Shift up all elements of stack a by one" so faz sentido se
	** houver pelo menos 2 elementos -- com 0 ou 1, girar a lista nao
	** muda nada, entao nem vale a pena fazer nada (e, de novo, nada
	** de imprimir uma operacao que nao teve efeito nenhum).
	*/
	first = *a;
	/*
	** Guardamos o endereco do elemento que HOJE e o topo -- e ele
	** que vamos mandar pro final da fila.
	*/
	*a = first->next;
	/*
	** O segundo elemento vira o novo topo (a cabeca da lista agora
	** aponta pra ele).
	*/
	last = *a;
	while (last->next != NULL)
		last = last->next;
	/*
	** Andamos ate achar o ULTIMO no da lista (aquele cujo "next" ja
	** e NULL) -- e o mesmo padrao de busca que ja usamos em
	** stack_add_back.
	*/
	last->next = first;
	/*
	** Prendemos o antigo topo ("first") logo depois do ultimo
	** elemento, fazendo ele virar o novo fim da fila.
	*/
	first->next = NULL;
	/*
	** Fechamos a lista: o elemento que agora e o ultimo precisa
	** apontar pra NULL, senao ele ficaria "apontando de volta" pra
	** algum lugar antigo da lista (um erro classico de esquecer
	** de fechar a ponta solta depois de mover um no).
	*/
	if (print)
		write(1, "ra\n", 3);
}

/*
** void rb(t_stack **b, int print)
**
** Espelho exato de ra, trocando "a" por "b".
*/
void	rb(t_stack **b, int print)
{
	t_stack	*first;
	t_stack	*last;

	if (*b == NULL || (*b)->next == NULL)
		return ;
	first = *b;
	*b = first->next;
	last = *b;
	while (last->next != NULL)
		last = last->next;
	last->next = first;
	first->next = NULL;
	if (print)
		write(1, "rb\n", 3);
}

/*
** void rr(t_stack **a, t_stack **b, int print)
**
** Mesma ideia de ss() em swap.c: reaproveita ra e rb com print = 0,
** e imprime "rr" uma unica vez -- sem duplicar a logica de girar a
** lista.
*/
void	rr(t_stack **a, t_stack **b, int print)
{
	ra(a, 0);
	rb(b, 0);
	if (print)
		write(1, "rr\n", 3);
}

/*
** ============================================================
** COMO TESTAR ESTE ARQUIVO (rotate.c)
** ============================================================
** ra/rb/rr precisam de nos criados por stack_new/stack_add_back:
**
**   cc -Wall -Wextra -Werror -Iincludes src/error.c \
**      stack/stack_create.c operations/rotate.c teste.c -o teste
**
** ---------- TESTE 1: ra manda o topo pro final --------------------
**
** int main(void)
** {
**     t_stack *a;
**
**     a = NULL;
**     stack_add_back(&a, stack_new(1));
**     stack_add_back(&a, stack_new(2));
**     stack_add_back(&a, stack_new(3));
**     ra(&a, 1);
**     if (a->value == 2 && a->next->value == 3 && a->next->next->value == 1)
**         write(1, "OK: ra transformou 1,2,3 -> 2,3,1\n", 35);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
** Saida esperada: primeiro "ra" (impresso pela funcao), depois
** "OK: ...".
**
** ---------- TESTE 2: ra com 0 ou 1 elemento nao faz nada ----------
**
** int main(void)
** {
**     t_stack *a;
**
**     a = stack_new(7);
**     ra(&a, 1);
**     if (a->value == 7 && a->next == NULL)
**         write(1, "OK: ra nao mudou nada com 1 elemento\n", 38);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
** Saida esperada: SO "OK: ..." -- nenhuma linha "ra" deve aparecer.
**
** ---------- TESTE 3: rr gira as duas stacks e imprime SO "rr" -----
**
** int main(void)
** {
**     t_stack *a;
**     t_stack *b;
**
**     a = NULL;
**     b = NULL;
**     stack_add_back(&a, stack_new(1));
**     stack_add_back(&a, stack_new(2));
**     stack_add_back(&b, stack_new(1));
**     stack_add_back(&b, stack_new(2));
**     rr(&a, &b, 1);
**     if (a->value == 2 && b->value == 2)
**         write(1, "OK: rr girou as duas ao mesmo tempo\n", 37);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
** Saida esperada: SO a linha "rr" (nunca "ra" e "rb" separados),
** seguida de "OK: ...".
**
** (Testado de verdade via WSL/gcc: os 3 cenarios se comportaram
** exatamente como descrito, incluindo a impressao de "rr" uma
** unica vez.)
** ============================================================
*/
