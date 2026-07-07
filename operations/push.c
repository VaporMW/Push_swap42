/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 by marcde-c                 #+#    #+#             */
/*   Updated: 2026/07/07 by marcde-c                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Este arquivo tem DUAS funcoes: pa e pb. Sao as primeiras das
** "operacoes do Push_swap" que o subject pede -- os unicos
** movimentos que passam elementos de UMA stack pra OUTRA.
**
** - pa: pega o elemento do topo de b e poe no topo de a.
** - pb: pega o elemento do topo de a e poe no topo de b.
**
** Lembrando da nossa escolha de design (explicada no push_swap.h e
** em stack_create.c): o "topo" da stack e sempre o PRIMEIRO no da
** lista ligada (a cabeca, o ponteiro "*a" ou "*b" em si). Isso e
** parecido com uma pilha de pratos: voce so mexe no prato de cima,
** nunca no do meio ou do fundo direto.
**
** Por que pa e pb nao tem um parametro "print" (diferente de sa, ra,
** etc, que vamos ver nos proximos arquivos)? Porque, pelo subject,
** nao existe nenhuma operacao composta que "engula" um pa ou pb por
** dentro (ss e sa+sb, rr e ra+rb, mas nao ha uma operacao que junte
** pa+pb). Entao pa e pb sempre imprimem seu nome quando executam de
** verdade -- nao precisam de uma chave pra ficar "caladas".
*/

#include "push_swap.h"

/*
** void pa(t_stack **a, t_stack **b)
**
** Por que "void" no retorno?
**   Assim como sa, ra, etc, essa funcao e uma ACAO ("mova isso pra
**   ali"), nao uma pergunta. Ela nao devolve nenhuma informacao nova
**   pra quem chamou -- so tem efeito nas duas stacks (por isso
**   trabalha com ponteiro pra ponteiro nas duas, como veremos
**   abaixo).
**
** Por que "t_stack **a" e "t_stack **b" (ponteiro pra ponteiro nos
** DOIS)?
**   Porque mover um elemento entre stacks significa, no minimo,
**   trocar quem e a "cabeca" de uma delas (quem vira o novo topo).
**   Se recebessemos "t_stack *a" (sem o duplo ponteiro), a funcao
**   ate conseguiria montar a ligacao certa por dentro, mas o
**   ponteiro de fora (o "a" ou "b" que o main, ou o algoritmo de
**   sort, esta usando) nunca ficaria sabendo que o topo mudou -- e
**   como reorganizar os moveis de uma casa que nao e a sua: la
**   dentro fica diferente, mas o dono da casa nunca vai saber.
*/
void	pa(t_stack **a, t_stack **b)
{
	t_stack	*moved;

	if (*b == NULL)
		return ;
	/*
	** "Do nothing if b is empty", pede o subject. Se nao ha nenhum
	** elemento em b, nao existe nada pra mover -- entao saimos da
	** funcao sem fazer nada e, principalmente, SEM IMPRIMIR nada
	** (uma operacao que nao aconteceu de verdade nao pode aparecer
	** na lista de instrucoes).
	*/
	moved = *b;
	/*
	** Guardamos o endereco do topo atual de b -- e o elemento que
	** vamos "carregar" pra stack a.
	*/
	*b = (*b)->next;
	/*
	** Atualizamos b pra apontar pro SEGUNDO elemento (que agora vira
	** o novo topo de b). E como tirar o prato de cima de uma pilha:
	** o prato que estava embaixo dele automaticamente vira o novo
	** topo.
	*/
	moved->next = *a;
	/*
	** Aqui ligamos o elemento que estamos movendo na frente da
	** stack a atual: o "next" dele passa a apontar pro que ERA o
	** topo de a.
	*/
	*a = moved;
	/*
	** E finalmente "moved" vira o novo topo de a. Nessas quatro
	** linhas (moved, *b, moved->next, *a) a gente essencialmente
	** "arrancou" o elemento de uma corrente e "encaixou" ele na
	** frente de outra -- sem precisar copiar valor nenhum, so
	** religando ponteiros, que e bem mais barato (rapido) do que
	** copiar dados.
	*/
	write(1, "pa\n", 3);
	/*
	** So imprimimos "pa" DEPOIS de confirmar que o movimento
	** realmente aconteceu. Isso segue a regra do subject: cada
	** operacao impressa representa um movimento que de fato foi
	** executado nas stacks.
	*/
}

/*
** void pb(t_stack **a, t_stack **b)
**
** E o espelho exato de pa: mesma logica, so que tirando do topo de a
** e colocando no topo de b. Nao repetimos a explicacao linha a linha
** de novo porque e literalmente a mesma ideia com "a" e "b" trocados
** de lugar -- vale a pena comparar as duas funcoes lado a lado pra
** perceber esse espelhamento.
*/
void	pb(t_stack **a, t_stack **b)
{
	t_stack	*moved;

	if (*a == NULL)
		return ;
	moved = *a;
	*a = (*a)->next;
	moved->next = *b;
	*b = moved;
	write(1, "pb\n", 3);
}

/*
** ============================================================
** COMO TESTAR ESTE ARQUIVO (push.c)
** ============================================================
** pa/pb precisam de nos criados por stack_new/stack_add_back (que
** por sua vez dependem de ft_error se o malloc falhar):
**
**   cc -Wall -Wextra -Werror -Iincludes src/error.c \
**      stack/stack_create.c operations/push.c teste.c -o teste
**
** ---------- TESTE 1: pb move o topo de a pro topo de b -----------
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
**     pb(&a, &b);
**     if (b != NULL && b->value == 1 && a->value == 2)
**         write(1, "OK: pb moveu o topo de a pro topo de b\n", 40);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
** Saida esperada: primeiro a linha "pb" (impressa pela propria
** funcao), depois "OK: ...".
**
** ---------- TESTE 2: pa com b vazio nao faz nada e nao imprime ---
**
** int main(void)
** {
**     t_stack *a;
**     t_stack *b;
**
**     a = stack_new(5);
**     b = NULL;
**     pa(&a, &b);
**     if (a != NULL && a->value == 5 && b == NULL)
**         write(1, "OK: pa nao fez nada com b vazio\n", 33);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
** Saida esperada: SO a linha "OK: ..." -- nenhuma linha "pa" deve
** aparecer, porque a operacao nao aconteceu de verdade.
**
** ---------- TESTE 3: ida e volta (pb depois pa) devolve o valor --
**
** int main(void)
** {
**     t_stack *a;
**     t_stack *b;
**
**     a = NULL;
**     b = NULL;
**     stack_add_back(&a, stack_new(10));
**     pb(&a, &b);
**     pa(&a, &b);
**     if (a != NULL && a->value == 10 && b == NULL)
**         write(1, "OK: pb + pa devolveu o valor original\n", 39);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
**
** (Esses 3 cenarios ja foram testados de verdade via WSL/gcc: os
** valores e a ordem de impressao saem exatamente como descrito.)
** ============================================================
*/
