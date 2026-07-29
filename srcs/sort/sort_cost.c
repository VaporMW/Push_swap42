/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_cost.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/29 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/29 12:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	sort_min_pos(t_stack *stack)
{
	int	pos;
	int	best;
	int	value;

	if (stack == NULL)
		return (0);
	pos = 0;
	best = 0;
	value = stack->index;
	while (stack != NULL)
	{
		if (stack->index < value)
		{
			value = stack->index;
			best = pos;
		}
		stack = stack->next;
		pos++;
	}
	return (best);
}

int	sort_target_pos(t_stack *a, int index)
{
	t_stack	*node;
	int		pos;
	int		best;
	int		value;

	node = a;
	pos = 0;
	best = -1;
	value = 0;
	while (node != NULL)
	{
		if (node->index > index && (best < 0 || node->index < value))
		{
			value = node->index;
			best = pos;
		}
		node = node->next;
		pos++;
	}
	if (best < 0)
		return (sort_min_pos(a));
	return (best);
}

static t_move	pick_best(t_stack *a, t_stack *b, int size_a, int size_b)
{
	t_move	best;
	t_move	cur;
	int		pos;

	pos = 0;
	best.cost = -1;
	while (b != NULL)
	{
		cur.b = sort_rot_signed(pos, size_b);
		if (best.cost < 0 || (cur.b > -best.cost && cur.b < best.cost))
		{
			cur.a = sort_rot_signed(sort_target_pos(a, b->index), size_a);
			cur.cost = sort_move_cost(cur);
			if (best.cost < 0 || cur.cost < best.cost)
				best = cur;
		}
		b = b->next;
		pos++;
	}
	return (best);
}

void	sort_insert_back(t_stack **a, t_stack **b, t_strategy *opt)
{
	int	size_a;
	int	size_b;

	size_a = stack_size(*a);
	size_b = stack_size(*b);
	while (*b != NULL)
	{
		sort_apply_move(a, b, pick_best(*a, *b, size_a, size_b), opt);
		pa(a, b, opt);
		size_a++;
		size_b--;
	}
	sort_align(a, opt);
}

void	sort_align(t_stack **a, t_strategy *opt)
{
	int	pos;
	int	size;

	size = stack_size(*a);
	pos = sort_min_pos(*a);
	if (pos <= size - pos)
	{
		while (pos-- > 0)
			ra(a, 1, opt);
	}
	else
	{
		while (pos++ < size)
			rra(a, 1, opt);
	}
}
