/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/16 15:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Raiz quadrada aproximada; faixas de 2 * raiz dao bons resultados. */
static int	chunk_size(int size)
{
	int	root;

	root = 1;
	while (root * root < size)
		root++;
	return (root * 2);
}

/*
** Usa a stack b como area temporaria: manda os indices em faixas
** crescentes. A metade baixa de cada faixa desce com rb, deixando
** os indices maiores sempre perto do topo de b.
*/
static void	push_chunks(t_stack **a, t_stack **b, int chunk)
{
	int	limit;
	int	sent;

	limit = chunk;
	sent = 0;
	while (*a != NULL)
	{
		if ((*a)->index < limit)
		{
			pb(a, b);
			if ((*b)->index < limit - chunk / 2)
				rb(b, 1);
			sent++;
			if (sent == limit)
				limit += chunk;
		}
		else
			ra(a, 1);
	}
}

static int	max_position(t_stack *b)
{
	int	i;
	int	pos;
	int	max;

	i = 0;
	pos = 0;
	max = b->index;
	while (b != NULL)
	{
		if (b->index > max)
		{
			max = b->index;
			pos = i;
		}
		b = b->next;
		i++;
	}
	return (pos);
}

/* Escolhe o caminho mais curto ate o maior indice de b. */
static void	bring_max_to_top(t_stack **b)
{
	int	pos;
	int	size;

	pos = max_position(*b);
	size = stack_size(*b);
	if (pos <= size - pos)
	{
		while (pos > 0)
		{
			rb(b, 1);
			pos--;
		}
	}
	else
	{
		while (pos < size)
		{
			rrb(b, 1);
			pos++;
		}
	}
}

/*
** Estrategia MEDIUM, O(n raiz de n): indexa, manda tudo pra b em
** faixas e volta puxando sempre o maior indice, que fica perto do
** topo gracas a divisao feita na ida.
*/
void	sort_medium(t_stack **a, t_stack **b)
{
	int	size;

	size = stack_size(*a);
	if (size <= 3)
	{
		sort_small(a, b);
		return ;
	}
	assign_index(*a);
	push_chunks(a, b, chunk_size(size));
	while (*b != NULL)
	{
		bring_max_to_top(b);
		pa(a, b);
	}
}
