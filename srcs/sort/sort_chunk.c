/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_chunk.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 14:17:45 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/29 12:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

#define CHUNK_FACTOR 5

static int	get_chunk_size(int size)
{
	int	root;

	root = 1;
	while ((root + 1) <= size / (root + 1))
		root++;
	root = root * CHUNK_FACTOR;
	if (root < 2)
		root = 2;
	return (root);
}

static int	nearest_target(t_stack *a, int end, int size)
{
	int	pos;
	int	first;
	int	last;

	pos = 0;
	first = -1;
	last = -1;
	while (a != NULL)
	{
		if (a->index < end)
		{
			if (first < 0)
				first = pos;
			last = pos;
		}
		a = a->next;
		pos++;
	}
	if (first <= size - last)
		return (first);
	return (last - size);
}

static void	rotate_a(t_stack **a, int rot, t_strategy *opt)
{
	while (rot > 0)
	{
		ra(a, 1, opt);
		rot--;
	}
	while (rot < 0)
	{
		rra(a, 1, opt);
		rot++;
	}
}

static void	push_chunks(t_stack **a, t_stack **b, int chunk, t_strategy *opt)
{
	int	end;

	end = chunk;
	while (stack_size(*a) > 3)
	{
		rotate_a(a, nearest_target(*a, end, stack_size(*a)), opt);
		pb(a, b, opt);
		if ((*b)->index < end - chunk / 2)
			rb(b, 1, opt);
		end++;
	}
}

void	sort_chunk(t_stack **a, t_stack **b, t_strategy *opt)
{
	int	size;

	size = stack_size(*a);
	if (size <= 5)
	{
		sort_small(a, b, opt);
		return ;
	}
	push_chunks(a, b, get_chunk_size(size), opt);
	sort_three(a, opt);
	sort_insert_back(a, b, opt);
}
