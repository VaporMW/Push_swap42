/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_greedy.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/29 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/29 12:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	dispatch(t_stack **a, t_stack **b, int low, t_strategy *opt)
{
	if ((*a)->index < low)
	{
		pb(a, b, opt);
		rb(b, 1, opt);
	}
	else
		pb(a, b, opt);
}

static void	sweep(t_stack **a, t_stack **b, int base, t_strategy *opt)
{
	int	left;
	int	steps;

	left = stack_size(*a);
	steps = left;
	while (steps-- > 0 && stack_size(*a) > 3)
	{
		if ((*a)->index >= base + (left * 2) / 3)
			ra(a, 1, opt);
		else
			dispatch(a, b, base + left / 3, opt);
	}
}

static void	push_phase(t_stack **a, t_stack **b, int size, t_strategy *opt)
{
	while (stack_size(*a) > 3)
		sweep(a, b, size - stack_size(*a), opt);
}

void	sort_greedy(t_stack **a, t_stack **b, t_strategy *opt)
{
	int	size;

	size = stack_size(*a);
	if (size <= 5)
	{
		sort_small(a, b, opt);
		return ;
	}
	push_phase(a, b, size, opt);
	sort_three(a, opt);
	sort_insert_back(a, b, opt);
}
