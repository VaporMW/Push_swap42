/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 by marcde-c                 #+#    #+#             */
/*   Updated: 2026/07/07 by marcde-c                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Este arquivo tem UMA funcao: ft_init.
**
** Pensa na struct t_all como uma mochila que o programa inteiro vai
** carregar do inicio ao fim: dentro dela tem a stack a, a stack b,
** qual estrategia de sort foi escolhida, e as metricas de bench.
**
** O problema e que, em C, quando voce declara uma struct (ou pega
** memoria com malloc pra ela), o conteudo de dentro NAO vem zerado
** por padrao. Os campos comecam com "lixo de memoria": valores que
** sobraram de outro programa que usou aquele pedaco de RAM antes.
** E como ler um caderno usado e achar rabiscos de outra pessoa nas
** paginas -- voce precisa apagar tudo antes de comecar a escrever.
**
** ft_init existe justamente pra fazer essa "faxina inicial": garantir
** que toda mochila comeca vazia e organizada, do mesmo jeito, sempre.
** Sem isso, poderiamos ter bugs bem dificeis de achar, tipo o programa
** achando que a stack b tem elementos quando na verdade e so lixo de
** memoria sendo interpretado como um ponteiro valido.
*/

#include "push_swap.h"

/*
** void ft_init(t_all *all)
**
** Por que "void" no retorno?
**   Porque essa funcao so tem um trabalho: arrumar os campos de uma
**   struct que ja existe. Ela nao "calcula" nada que precise ser
**   devolvido pra quem chamou -- e mais parecido com organizar uma
**   gaveta do que responder uma pergunta.
**
** Por que o parametro e "t_all *all" (um ponteiro) e nao "t_all all"?
**   Se a funcao recebesse "t_all all" (sem o asterisco), o C faria
**   uma COPIA inteira da struct só pra essa funcao usar, e qualquer
**   alteracao feita aqui dentro se perderia assim que a funcao
**   terminasse -- e como anotar num post-it e depois jogar fora: quem
**   chamou a funcao nunca veria a anotacao.
**   Com o ponteiro, a funcao recebe o ENDERECO da mochila de verdade
**   que existe no main (ou em outro lugar), entao qualquer mudanca
**   feita aqui "gruda" na struct original de fato.
*/
void	ft_init(t_all *all)
{
	all->a = NULL;
	/*
	** "all->a" e um jeito abreviado de escrever "(*all).a", ou seja:
	** "va ate o endereco que 'all' aponta, e pega o campo 'a' de la".
	** O operador "->" existe justamente pra evitar escrever
	** "(*all).a" toda hora quando se trabalha com ponteiro pra struct.
	**
	** Por que NULL e nao deixar como esta?
	**   NULL e o jeito padrao em C de dizer "este ponteiro nao aponta
	**   pra lugar nenhum ainda". E como colocar uma etiqueta de
	**   "vazio" numa caixa antes de guarda-la na prateleira: assim,
	**   mais tarde, quando o codigo perguntar "essa stack tem algum
	**   elemento?", a resposta (NULL) vai ser clara e confiavel, em
	**   vez de um endereco de memoria aleatorio que parece valido mas
	**   não é.
	*/
	all->b = NULL;
	/* Mesma ideia da linha de cima: a stack b comeca vazia, porque o
	** subject diz que, no inicio do programa, "the stack b is empty".
	*/
	all->strategy = ADAPTIVE;
	/*
	** ADAPTIVE e um dos valores do enum t_strategy que criamos no
	** header. Escolhemos ADAPTIVE como valor inicial porque o
	** subject diz: "This is the default behavior if no selector is
	** given" -- ou seja, se o usuario nao passar --simple, --medium
	** ou --complex, o programa deve se comportar como se tivesse
	** passado --adaptive. Deixar isso ja pronto aqui evita ter que
	** ficar checando "e se ninguem escolheu nada?" espalhado pelo
	** resto do codigo.
	*/
	all->bench.op_count = 0;
	/*
	** "all->bench" acessa a struct t_bench que mora dentro da t_all,
	** e ".op_count" acessa o campo dela. E tipo uma mochila (all) com
	** um bolso separado (bench) que tem varias coisinhas dentro
	** (op_count, disorder, time_elapsed). Zeramos op_count porque
	** nenhuma operacao (sa, pb, ra...) foi executada ainda -- o
	** contador de bench precisa comecar do zero, senao o --bench
	** mostraria um numero errado de operacoes no final.
	*/
	all->bench.disorder = 0.0;
	/*
	** Por que "double" teria sentido aqui (olhando o header) e por
	** que 0.0 e nao 0?
	**   disorder e um numero entre 0 e 1 (ex: 0.37, 73% de bagunca),
	**   entao ele precisa de casas decimais -- por isso o tipo e
	**   double, nao int. Escrevemos "0.0" (e nao soh "0") por
	**   clareza: deixa explicito pra quem le o codigo que aquele
	**   campo e um numero com casas decimais, mesmo que o C aceitasse
	**   os dois do mesmo jeito.
	*/
	all->bench.time_elapsed = 0.0;
	/*
	** Mesma logica: nenhum tempo passou ainda, entao comeca em 0.0.
	** Isso vai ser preenchido de verdade mais pra frente, quando
	** implementarmos o modo --bench (cronometrando antes e depois do
	** sort).
	*/
}

/*
** ============================================================
** COMO TESTAR ESTE ARQUIVO (init.c)
** ============================================================
** Compilar (so precisa do proprio init.c, ele nao depende de mais
** nenhum .c do projeto):
**
**   cc -Wall -Wextra -Werror -Iincludes src/init.c teste.c -o teste
**
** ---------- TESTE 1: as duas stacks comecam vazias (NULL) --------
**
** int main(void)
** {
**     t_all all;
**
**     ft_init(&all);
**     if (all.a == NULL && all.b == NULL)
**         write(1, "OK: a e b comecam NULL\n", 24);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
**
** ---------- TESTE 2: a estrategia padrao e ADAPTIVE --------------
**
** int main(void)
** {
**     t_all all;
**
**     ft_init(&all);
**     if (all.strategy == ADAPTIVE)
**         write(1, "OK: estrategia default e ADAPTIVE\n", 35);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
**
** ---------- TESTE 3: as metricas de bench comecam zeradas --------
**
** int main(void)
** {
**     t_all all;
**
**     ft_init(&all);
**     if (all.bench.op_count == 0 && all.bench.disorder == 0.0
**         && all.bench.time_elapsed == 0.0)
**         write(1, "OK: bench comeca zerado\n", 25);
**     else
**         write(1, "FALHOU\n", 7);
**     return (0);
** }
**
** Saida esperada nos 3 casos: a respectiva linha "OK: ...".
** ============================================================
*/
