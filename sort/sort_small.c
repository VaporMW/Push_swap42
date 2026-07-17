/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/16 15:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Funciona como uma tabela: cada uma das 6 ordens possiveis dos
** tres valores tem uma jogada pronta, no maximo 2 operacoes.
*/
static void	sort_three(t_stack **a)
{
	int	v0;
	int	v1;
	int	v2;

	v0 = (*a)->value;
	v1 = (*a)->next->value;
	v2 = (*a)->next->next->value;
	if (v0 < v1 && v1 < v2)
		return ;
	else if (v0 < v2 && v2 < v1)
	{
		rra(a, 1);
		sa(a, 1);
	}
	else if (v1 < v0 && v0 < v2)
		sa(a, 1);
	else if (v2 < v0 && v0 < v1)
		rra(a, 1);
	else if (v1 < v2 && v2 < v0)
		ra(a, 1);
	else
	{
		sa(a, 1);
		rra(a, 1);
	}
}

/*
** Ate 3 elementos resolve so na stack a. (void)b so cala o aviso
** de parametro nao usado; b mantem a assinatura das estrategias.
*/
void	sort_small(t_stack **a, t_stack **b)
{
	int	size;

	(void)b;
	size = stack_size(*a);
	if (size <= 1)
		return ;
	if (size == 2)
	{
		if ((*a)->value > (*a)->next->value)
			sa(a, 1);
		return ;
	}
	if (size == 3)
		sort_three(a);
}
