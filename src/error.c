/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 by marcde-c                 #+#    #+#             */
/*   Updated: 2026/07/07 by marcde-c                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Este arquivo cuida do tratamento de erro do programa inteiro.
** Ele so tem UMA funcao:
**
** - ft_error: imprime "Error\n" na stderr (saida de erro) e encerra
**   o programa imediatamente com um codigo de falha.
**
** Por que centralizar isso em uma unica funcao? Porque o subject pede
** que QUALQUER erro (parsing invalido, overflow, duplicata, etc.)
** produza exatamente a mesma saida: "Error" seguido de um '\n', escrito
** na stderr. Se cada parte do codigo escrevesse essa mensagem na mao,
** seria facil errar o texto ou esquecer o '\n' em algum lugar.
*/

#include "push_swap.h"

/*
** void ft_error(void)
**
** Por que "void" no retorno?
**   Porque essa funcao NUNCA devolve o controle para quem a chamou.
**   Ela termina o programa com exit(), entao nao existe "depois do
**   ft_error()" no fluxo do codigo. Um valor de retorno nao faria
**   sentido, ja que ninguem vai le-lo.
**
** Por que "void" nos parametros?
**   Porque a funcao nao precisa de nenhuma informacao extra para
**   fazer seu trabalho: a mensagem de erro e sempre a mesma, entao
**   nao ha argumento para receber.
*/
void	ft_error(void)
{
	write(2, "Error\n", 6);
	/*
	** write(fd, buffer, tamanho)
	**   - fd = 2       -> descritor de arquivo da stderr (saida de erro).
	**                     (0 = stdin, 1 = stdout, 2 = stderr)
	**   - "Error\n"    -> os bytes que queremos escrever.
	**   - 6            -> quantidade de bytes a escrever:
	**                     'E','r','r','o','r','\n' = 6 caracteres.
	**                     Nao contamos o '\0' porque write() nao usa
	**                     string C terminada em '\0', ele so escreve
	**                     exatamente a quantidade de bytes pedida.
	*/
	exit(EXIT_FAILURE);
	/*
	** exit(int status)
	**   - Encerra o programa imediatamente (nao volta para o main).
	**   - EXIT_FAILURE e uma constante de <stdlib.h> que normalmente
	**     vale 1, e indica ao sistema operacional que o programa
	**     terminou com erro.
	*/
}

/*
** ============================================================
** COMO TESTAR ESTE ARQUIVO (error.c)
** ============================================================
** Os 3 blocos abaixo sao exemplos de main() pra testar ft_error
** isoladamente. Isso e so documentacao (esta dentro de um
** comentario), entao nao interfere na compilacao normal do
** projeto. Pra usar de verdade: copie o main() desejado pra um
** arquivo a parte (ex: teste.c) e compile assim:
**
**   cc -Wall -Wextra -Werror -Iincludes src/error.c teste.c -o teste
**
** ---------- TESTE 1: a mensagem vai pra stderr, nao pra stdout ---
**
** int main(void)
** {
**     ft_error();
**     return (0);
** }
**
** Rodar assim, separando as duas saidas:
**   ./teste 2>err.txt 1>out.txt
**   cat out.txt   -> deve estar VAZIO
**   cat err.txt   -> deve conter "Error"
**
** ---------- TESTE 2: o codigo de saida (exit code) e 1 -----------
**
** int main(void)
** {
**     ft_error();
**     return (0);
** }
**
** Rodar assim:
**   ./teste 2>/dev/null
**   echo $?   -> deve imprimir 1
**
** ---------- TESTE 3: nada depois de ft_error() e executado -------
**
** int main(void)
** {
**     ft_error();
**     write(1, "NUNCA DEVERIA APARECER\n", 24);
**     return (0);
** }
**
** Rodar assim:
**   ./teste
** Saida esperada: so "Error" (na stderr). A frase
** "NUNCA DEVERIA APARECER" nunca deve aparecer, porque exit()
** dentro de ft_error() encerra o programa antes de chegar la.
**
** (Esses 3 testes ja foram executados de verdade durante o
** desenvolvimento: stdout ficou vazio, stderr mostrou "Error",
** e o exit code confirmado foi 1.)
** ============================================================
*/
