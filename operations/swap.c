/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 by marcde-c                 #+#    #+#             */
/*   Updated: 2026/07/07 by marcde-c                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Este arquivo tem TRES funcoes: sa, sb e ss.
**
** - sa: troca os dois primeiros elementos do TOPO da stack a de lugar.
** - sb: mesma coisa, mas na stack b.
** - ss: faz sa e sb ao MESMO TEMPO, mas imprime UMA SO LINHA ("ss"),
**   nao duas linhas separadas ("sa" e "sb"). O subject e claro sobre
**   isso: "ss: sa and sb at the same time" -- e o "ao mesmo tempo"
**   aqui quer dizer, na pratica, "conta como UMA operacao so pro
**   contador de operacoes", nao que o computador execute as duas
**   coisas literalmente no mesmo instante (isso nao existe num
**   processador comum rodando uma linha de codigo por vez).
**
** Por que sa/sb/ss recebem um parametro "int print" (diferente de
** pa/pb, que vimos em push.c)?
**   Porque ss PRECISA reaproveitar a logica de sa e sb sem deixar
**   elas imprimirem nada -- senao "ss" viraria 3 linhas de saida
**   ("sa", "sb", "ss") quando deveria ser so 1. O parametro print
**   e o "interruptor" que deixa a gente decidir: "faca a troca, mas
**   fique calado" (print = 0) ou "faca a troca e anuncie" (print =
**   1). Isso evita duplicar a logica de troca dentro de ss -- e
**   otimizacao de codigo (menos linhas, menos chance de bug) e nao
**   so estetica.
*/

#include "push_swap.h"

/*
** void sa(t_stack **a, int print)
**
** Por que "t_stack **a" (ponteiro pra ponteiro) mesmo trocando so
** os DOIS PRIMEIROS elementos, sem tirar ninguem da lista?
**   Porque o primeiro elemento da lista (o topo) MUDA: depois da
**   troca, quem era o segundo vira o primeiro. Isso significa que o
**   ponteiro "*a" (que aponta pra cabeca da lista) precisa passar a
**   apontar pra um endereco diferente -- e, de novo, so conseguimos
**   alterar esse ponteiro de fora se recebermos o endereco dele
**   (ponteiro pra ponteiro), no mesmo espirito que ja vimos em
**   stack_add_back e em pa/pb.
**
** Por que "int print" e nao "bool print"?
**   C puro (sem incluir <stdbool.h>, que nao faz parte da lista de
**   headers que estamos usando) nao tem um tipo booleano nativo.
**   Por convencao antiga (e ainda muito usada em C), qualquer
**   inteiro diferente de 0 e tratado como "verdadeiro" num "if", e 0
**   e tratado como "falso". Entao "int print" com valores 0 ou 1
**   funciona exatamente como um booleano funcionaria.
*/
void	sa(t_stack **a, int print)
{
	t_stack	*first;
	t_stack	*second;

	if (*a == NULL || (*a)->next == NULL)
		return ;
	/*
	** O subject e explicito: "Do nothing if there is only one or no
	** elements." Ou seja, com 0 ou 1 elemento nao ha "dois primeiros"
	** pra trocar, entao saimos sem fazer nada e sem imprimir nada.
	** Usamos "||" (ou) porque QUALQUER uma das duas condicoes ja
	** basta pra decidir que nao ha o que trocar -- nao precisamos
	** que as duas sejam verdadeiras ao mesmo tempo.
	*/
	first = *a;
	second = (*a)->next;
	/*
	** Guardamos os enderecos dos dois primeiros nos antes de mexer
	** em qualquer "next" -- se a gente comecasse a religar os
	** ponteiros sem guardar essas referencias antes, perderiamos o
	** caminho pro resto da lista no meio do processo.
	*/
	first->next = second->next;
	/*
	** O que era o primeiro no agora vai passar pra segunda posicao,
	** entao ele precisa apontar pra frente pro que vinha DEPOIS do
	** segundo no (pulando o segundo, que vai ficar na frente dele).
	*/
	second->next = first;
	/*
	** O que era o segundo no agora vira o primeiro, entao ele passa
	** a apontar pro no que era o primeiro (que acabamos de
	** reposicionar como "o de tras").
	*/
	*a = second;
	/*
	** Atualizamos a cabeca da lista: agora "second" e o novo topo.
	** Depois dessas quatro linhas, a ordem "first, second, resto..."
	** virou "second, first, resto..." -- exatamente uma troca dos
	** dois primeiros, sem tocar em mais nenhum outro no.
	*/
	if (print)
		write(1, "sa\n", 3);
	/*
	** So imprimimos "sa" se o chamador pediu (print != 0). Quando
	** ss() chamar essa funcao internamente com print = 0, a troca
	** acontece do mesmo jeito, mas nada e escrito na tela aqui --
	** quem vai escrever e a propria ss(), uma unica vez.
	*/
}

/*
** void sb(t_stack **b, int print)
**
** Espelho exato de sa, trocando "a" por "b". Mesma logica, mesma
** ordem de raciocinio -- vale comparar as duas lado a lado.
*/
void	sb(t_stack **b, int print)
{
	t_stack	*first;
	t_stack	*second;

	if (*b == NULL || (*b)->next == NULL)
		return ;
	first = *b;
	second = (*b)->next;
	first->next = second->next;
	second->next = first;
	*b = second;
	if (print)
		write(1, "sb\n", 3);
}

/*
** void ss(t_stack **a, t_stack **b, int print)
**
** Por que ss NAO reimplementa a logica de troca com suas proprias
** variaveis "first"/"second", igual sa e sb fazem?
**   Porque isso seria repetir o mesmo codigo duas vezes dentro do
**   projeto (uma vez em sa, outra "colada" dentro de ss) -- se um
**   dia precisarmos corrigir um bug na logica de troca, teriamos
**   que lembrar de corrigir em dois lugares. Chamando sa(a, 0) e
**   sb(b, 0) de dentro de ss, reaproveitamos o codigo que ja existe
**   e testamos: e o principio de "nao se repita" (DRY, don't repeat
**   yourself), que deixa o codigo mais facil de manter e menos
**   propenso a erro.
*/
void	ss(t_stack **a, t_stack **b, int print)
{
	sa(a, 0);
	sb(b, 0);
	/*
	** Passamos print = 0 pra garantir que sa e sb NAO imprimam nada
	** sozinhas aqui dentro -- quem vai anunciar a operacao e so a
	** linha abaixo.
	*/
	if (print)
		write(1, "ss\n", 3);
	/*
	** Uma unica linha "ss" representa as duas trocas que acabaram de
	** acontecer, exatamente como o subject pede.
	*/
}

/*
** ============================================================
** COMO TESTAR ESTE ARQUIVO (swap.c)
** ============================================================
** sa/sb/ss precisam de nos criados por stack_new/stack_add_back:
**
**   cc -Wall -Wextra -Werror -Iincludes src/error.c \
**      stack/stack_create.c operations/swap.c teste.c -o teste
**
** ---------- TESTE 1: sa troca os dois primeiros elementos --------
**
** int main(void)
** {
**     t_stack *a;
**
**     a = NULL;
**     stack_add_back(&a, stack_new(1));
**     stack_add_back(&a, stack_new(2));
**     stack_add_back(&a, stack_new(3));
**     sa(&a, 1);
**     if (a->value == 2 && a->next->value == 1 && a->next->next->value == 3)
**         write(1, "OK: sa trocou 1,2,3 -> 2,1,3\n", 30);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
** Saida esperada: primeiro "sa" (impresso pela funcao), depois
** "OK: ...".
**
** ---------- TESTE 2: sa com 0 ou 1 elemento nao faz nada ----------
**
** int main(void)
** {
**     t_stack *a;
**
**     a = stack_new(9);
**     sa(&a, 1);
**     if (a->value == 9 && a->next == NULL)
**         write(1, "OK: sa nao mudou nada com 1 elemento\n", 38);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
** Saida esperada: SO a linha "OK: ..." -- nenhuma linha "sa" deve
** aparecer (o subject pede "do nothing" nesse caso).
**
** ---------- TESTE 3: ss troca as duas stacks e imprime SO "ss" ---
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
**     ss(&a, &b, 1);
**     if (a->value == 2 && b->value == 2)
**         write(1, "OK: ss trocou as duas ao mesmo tempo\n", 38);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
** Saida esperada: SO a linha "ss" (nunca "sa" e "sb" separados),
** seguida de "OK: ...".
**
** (Testado de verdade via WSL/gcc: os 3 cenarios se comportaram
** exatamente como descrito, incluindo a impressao de "ss" uma
** unica vez.)
** ============================================================
*/
