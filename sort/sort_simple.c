/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/16 15:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Devolve a posicao do menor valor da lista (0 = topo). */
static int	find_min_index(t_stack *a)
{
	t_stack	*cur;
	int		min_value;
	int		min_index;
	int		i;

	min_value = a->value;
	min_index = 0;
	i = 0;
	cur = a;
	while (cur != NULL)
	{
		if (cur->value < min_value)
		{
			min_value = cur->value;
			min_index = i;
		}
		cur = cur->next;
		i++;
	}
	return (min_index);
}

/* Escolhe o caminho mais curto ate o topo: ra ou rra. */
static void	rotate_to_top(t_stack **a, int index, int size)
{
	int	i;

	if (index <= size - index)
	{
		i = 0;
		while (i < index)
		{
			ra(a, 1);
			i++;
		}
	}
	else
	{
		i = 0;
		while (i < size - index)
		{
			rra(a, 1);
			i++;
		}
	}
}

/*
** Estrategia SIMPLE, O(n2), por extracao do minimo: traz o menor
** pro topo, manda pra b e repete ate sobrar so o maior em a.
** b termina em ordem decrescente, entao os pa do final devolvem
** tudo ja ordenado.
*/
void	sort_simple(t_stack **a, t_stack **b)
{
	int	size;
	int	index;

	size = stack_size(*a);
	if (size <= 3)
	{
		sort_small(a, b);
		return ;
	}
	while (size > 1)
	{
		index = find_min_index(*a);
		rotate_to_top(a, index, size);
		pb(a, b);
		size--;
	}
	while (*b != NULL)
		pa(a, b);
}
