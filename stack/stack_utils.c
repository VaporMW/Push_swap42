/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 by marcde-c                 #+#    #+#             */
/*   Updated: 2026/07/07 by marcde-c                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Este arquivo, por enquanto, tem UMA funcao: stack_size.
**
** Ele existe pra guardar pequenas funcoes "de apoio" que varias
** partes do projeto vao precisar consultar sobre a stack (por
** exemplo, "quantos elementos ela tem?"), sem que essas perguntas
** se misturem com o codigo que CRIA a lista (isso fica em
** stack_create.c) ou o codigo que MEXE nos elementos (isso fica em
** operations/). E como separar, numa caixa de ferramentas, o
** compartimento da "trena de medir" do compartimento das "chaves de
** fenda" -- ferramentas diferentes, guardadas em lugares diferentes,
** mesmo fazendo parte da mesma caixa.
**
** Mais funcoes de utilidade (tipo achar o maior valor, achar o
** menor, etc.) vao entrar aqui mais pra frente, quando comecarmos a
** escrever os algoritmos de sort.
*/

#include "push_swap.h"

/*
** int stack_size(t_stack *stack)
**
** Por que o retorno e "int" e nao "void"?
**   Diferente de ft_init ou ft_free_stack (que so arrumam algo e
**   nao precisam "responder" nada), essa funcao existe justamente
**   pra RESPONDER uma pergunta: "quantos elementos tem essa stack?".
**   Quem chamar stack_size vai guardar esse numero numa variavel e
**   usar ele depois (por exemplo, pra decidir se a stack ja esta
**   ordenada, ou pra saber quantas vezes repetir um laco de sort).
**   Um "int" e o tipo certo aqui porque contamos elementos com
**   numeros inteiros (nao faz sentido ter "2.5 elementos" na lista).
**
** Por que o parametro e "t_stack *stack" (ponteiro simples) e nao
** ponteiro pra ponteiro?
**   Porque essa funcao so precisa PASSEAR pela lista pra contar --
**   ela nunca precisa trocar o ponteiro original nem criar/apagar
**   nenhum no. E soh "olhar e contar", entao um ponteiro simples
**   (que aponta pro primeiro no) e suficiente, do mesmo jeito que
**   voce nao precisa do endereco da casa de alguem so pra contar
**   quantas pessoas moram nela -- basta poder olhar la dentro.
*/
int	stack_size(t_stack *stack)
{
	int	count;

	count = 0;
	/*
	** Comecamos o contador do zero -- ainda nao vimos nenhum
	** elemento.
	*/
	while (stack != NULL)
	{
		count++;
		stack = stack->next;
		/*
		** A cada volta do laco: contamos mais um elemento e depois
		** avancamos "stack" pro proximo no da corrente. Repara que
		** aqui estamos reaproveitando a propria variavel local
		** "stack" pra andar pela lista -- isso e seguro porque
		** "stack" e uma copia do ponteiro original (recebida por
		** valor), entao mudar ela aqui dentro NAO afeta o ponteiro
		** de quem chamou a funcao. E como rabiscar um mapa
		** fotocopiado pra ir marcando por onde voce ja passou: o
		** mapa original, de quem te emprestou a copia, continua
		** intacto.
		*/
	}
	return (count);
	/*
	** Quando "stack" finalmente vira NULL (chegamos no fim da
	** corrente), devolvemos quantos elementos contamos no caminho.
	*/
}

/*
** ============================================================
** COMO TESTAR ESTE ARQUIVO (stack_utils.c)
** ============================================================
** stack_size so precisa de si mesma pra funcionar, mas pra montar
** uma lista de teste vamos usar stack_new/stack_add_back (que por
** sua vez usam ft_error se o malloc falhar):
**
**   cc -Wall -Wextra -Werror -Iincludes src/error.c \
**      stack/stack_create.c stack/stack_utils.c teste.c -o teste
**
** ---------- TESTE 1: lista vazia (NULL) tem tamanho 0 ------------
**
** int main(void)
** {
**     if (stack_size(NULL) == 0)
**         write(1, "OK: size de NULL e 0\n", 22);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
**
** ---------- TESTE 2: lista com 1 elemento tem tamanho 1 ----------
**
** int main(void)
** {
**     t_stack *lista;
**
**     lista = stack_new(99);
**     if (stack_size(lista) == 1)
**         write(1, "OK: size de 1 elemento e 1\n", 28);
**     else
**         write(1, "FALHOU\n", 7);
**     free(lista);
**     return (0);
** }
**
** ---------- TESTE 3: lista com N elementos tem tamanho N ---------
**
** int main(void)
** {
**     t_stack *lista;
**     int i;
**
**     lista = NULL;
**     i = 0;
**     while (i < 5)
**     {
**         stack_add_back(&lista, stack_new(i));
**         i++;
**     }
**     if (stack_size(lista) == 5)
**         write(1, "OK: size de 5 elementos e 5\n", 29);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
**
** (Confirmado na pratica: size(NULL) = 0 e size apos montar uma
** lista de 3 elementos = 3, durante os testes reais do projeto.)
** ============================================================
*/
