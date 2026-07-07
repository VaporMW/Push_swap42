/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 by marcde-c                 #+#    #+#             */
/*   Updated: 2026/07/07 by marcde-c                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Este arquivo tem DUAS funcoes:
**
** - ft_free_stack: libera todos os nos de UMA stack (lista ligada).
** - ft_free_all: chama ft_free_stack pra stack a e pra stack b, ou
**   seja, libera a mochila (t_all) inteira de uma vez.
**
** Por que isso importa tanto? Porque cada elemento da nossa stack
** (cada t_stack) foi criado com malloc, mais pra frente, quando
** implementarmos stack_new(). E toda vez que voce pede memoria
** "emprestada" ao sistema com malloc, o C nao devolve ela sozinho
** quando voce termina de usar -- diferente de outras linguagens
** (Python, Java) que tem um "faxineiro automatico" (garbage
** collector). Em C, se voce nao devolve com free(), essa memoria
** fica "reservada" pro seu programa ate ele fechar. Isso se chama
** memory leak (vazamento de memoria), e a 42 reprova o projeto
** inteiro se isso acontecer -- entao essa funcao nao e um detalhe,
** e uma peca central do projeto.
*/

#include "push_swap.h"

/*
** void ft_free_stack(t_stack **stack)
**
** Por que "void" no retorno?
**   Assim como o ft_init, essa funcao so faz uma tarefa de "limpeza"
**   nos dados que ja existem. Ela nao produz um resultado novo pra
**   devolver, entao nao faz sentido retornar nada.
**
** Por que o parametro e "t_stack **stack" (ponteiro PRA ponteiro)
** e nao so "t_stack *stack"?
**   Aqui mora a parte mais confusa pra quem esta aprendendo ponteiro,
**   entao vamos com calma e uma analogia:
**
**   Pensa numa stack como uma corrente de post-its colados um no
**   outro. A variavel "t_stack *a" (la no main, ou dentro da t_all)
**   e o post-it que diz "o primeiro da corrente esta aqui". Se essa
**   funcao recebesse so "t_stack *stack" (uma copia desse post-it),
**   ela conseguiria seguir a corrente e jogar fora cada post-it —
**   mas no final, o post-it ORIGINAL (o "a" la fora) ainda ia
**   continuar apontando pro endereco onde o primeiro post-it
**   costumava estar. So que aquele post-it ja foi jogado no lixo
**   (free) — entao "a" vira o que chamamos de "ponteiro pendurado"
**   (dangling pointer): ele aponta pra um endereco que nao e mais
**   seu, e se alguem tentar ler ali, o programa pode dar
**   segmentation fault, ou pior, parecer que funciona e corromper
**   memoria de outra coisa sem avisar.
**
**   Com "t_stack **stack" (ponteiro pro post-it que aponta pro
**   post-it), a funcao recebe o ENDERECO de onde "a" mora. Isso
**   permite, no final da funcao, fazer "*stack = NULL" — ou seja,
**   apagar o proprio post-it original e escrever "vazio" nele. Assim
**   quem chamou a funcao fica com um ponteiro seguro (NULL) em vez
**   de um ponteiro pendurado.
*/
void	ft_free_stack(t_stack **stack)
{
	t_stack	*current;
	t_stack	*next;

	current = *stack;
	/*
	** "*stack" (com um asterisco) significa "o valor que stack
	** aponta", ou seja: o primeiro no de verdade da lista. Guardamos
	** ele numa variavel local "current" pra poder andar pela lista
	** sem mexer direto no ponteiro original ainda.
	*/
	while (current != NULL)
	{
		/*
		** Percorremos a lista ate current virar NULL, que e o jeito
		** que marcamos "acabou a corrente de post-its" (o ultimo no
		** tem "next = NULL").
		*/
		next = current->next;
		/*
		** Aqui esta o pulo do gato: guardamos o ENDERECO do proximo
		** no ANTES de liberar o no atual. Por que? Porque assim que
		** chamamos free(current) logo abaixo, o conteudo de
		** "current" (incluindo o campo current->next) nao pode mais
		** ser lido com seguranca -- e como jogar fora uma caixa e so
		** DEPOIS tentar ler o que estava escrito nela. Se a gente
		** nao guardasse "next" antes, perderiamos o caminho pro
		** resto da lista pra sempre (e isso viraria um memory leak
		** de todo o resto da stack).
		*/
		free(current);
		/*
		** free() devolve esse pedaco de memoria pro sistema
		** operacional. A partir daqui, "current" e um ponteiro
		** pendurado -- por isso nunca mais tocamos nele, so no
		** "next" que ja guardamos com seguranca.
		*/
		current = next;
		/*
		** Avancamos pro proximo no, repetindo o processo ate a lista
		** acabar.
		*/
	}
	*stack = NULL;
	/*
	** Depois de liberar todos os nos, apagamos o ponteiro original
	** (o "post-it" de fora) escrevendo NULL nele. Isso e o que
	** evita o "dangling pointer" que explicamos la em cima: agora,
	** se alguem checar "essa stack ainda tem elementos?", vai
	** encontrar NULL (vazio) de verdade, em vez de um endereco de
	** memoria que ja foi liberado.
	*/
}

/*
** void ft_free_all(t_all *all)
**
** Por que essa funcao existe se ft_free_stack ja faz o trabalho
** pesado?
**   Porque "t_all" tem DUAS stacks (a e b), e na hora de encerrar o
**   programa (ou dar ft_error no meio do caminho), e facil esquecer
**   de liberar uma delas se cada parte do codigo tiver que lembrar
**   de chamar ft_free_stack duas vezes, na ordem certa. Ter uma
**   funcao "ft_free_all" e como ter um unico botao de "desligar tudo"
**   em vez de ter que lembrar de desligar cada aparelho da casa um
**   por um -- menos chance de esquecer algo e causar um leak.
**
** Por que "t_all *all" (ponteiro simples) aqui, e nao ponteiro pra
** ponteiro como em ft_free_stack?
**   Porque aqui nao estamos liberando a propria struct "all" (ela
**   normalmente vive na stack do main, nao foi alocada com malloc),
**   so estamos usando o endereco dela pra alcancar e limpar os
**   campos "a" e "b" que moram dentro. Repara que, ao chamar
**   ft_free_stack, passamos "&all->a" e "&all->b" -- ou seja, o
**   ENDERECO desses campos -- porque ft_free_stack precisa do
**   ponteiro pra ponteiro pelo mesmo motivo explicado acima.
*/
void	ft_free_all(t_all *all)
{
	ft_free_stack(&all->a);
	ft_free_stack(&all->b);
}

/*
** ============================================================
** COMO TESTAR ESTE ARQUIVO (free.c)
** ============================================================
** free.c usa stack_new/stack_add_back (de stack_create.c) pra
** montar listas de teste, e stack_new usa ft_error (de error.c)
** se o malloc falhar -- entao o comando de compilacao precisa
** incluir os tres:
**
**   cc -Wall -Wextra -Werror -Iincludes src/error.c \
**      stack/stack_create.c src/free.c teste.c -o teste
**
** ---------- TESTE 1: liberar uma lista cheia zera o ponteiro -----
**
** int main(void)
** {
**     t_stack *lista;
**
**     lista = NULL;
**     stack_add_back(&lista, stack_new(1));
**     stack_add_back(&lista, stack_new(2));
**     stack_add_back(&lista, stack_new(3));
**     ft_free_stack(&lista);
**     if (lista == NULL)
**         write(1, "OK: lista virou NULL apos free\n", 32);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
**
** ---------- TESTE 2: liberar uma lista ja vazia nao trava --------
**
** int main(void)
** {
**     t_stack *lista;
**
**     lista = NULL;
**     ft_free_stack(&lista);
**     write(1, "OK: nao deu segfault numa lista ja vazia\n", 42);
**     return (0);
** }
**
** ---------- TESTE 3: ft_free_all libera a e b, sem leaks ---------
**
** int main(void)
** {
**     t_all all;
**
**     ft_init(&all);
**     stack_add_back(&all.a, stack_new(10));
**     stack_add_back(&all.b, stack_new(20));
**     ft_free_all(&all);
**     if (all.a == NULL && all.b == NULL)
**         write(1, "OK: a e b liberados\n", 21);
**     return (0);
** }
**
** Pra confirmar que NAO ha memory leak de verdade (o que a 42
** cobra muito), se voce tiver valgrind disponivel (comum no Linux/
** WSL), rode:
**   valgrind --leak-check=full ./teste
** A linha final deve mostrar "0 bytes in 0 blocks" perdidos.
** ============================================================
*/
