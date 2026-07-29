/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_move.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/29 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/29 12:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	sort_rot_signed(int pos, int size)
{
	if (pos <= size - pos)
		return (pos);
	return (pos - size);
}

int	sort_move_cost(t_move mv)
{
	int	steps_a;
	int	steps_b;

	steps_a = mv.a;
	if (steps_a < 0)
		steps_a = -steps_a;
	steps_b = mv.b;
	if (steps_b < 0)
		steps_b = -steps_b;
	if ((mv.a >= 0 && mv.b >= 0) || (mv.a <= 0 && mv.b <= 0))
	{
		if (steps_a > steps_b)
			return (steps_a);
		return (steps_b);
	}
	return (steps_a + steps_b);
}

static void	apply_both(t_stack **a, t_stack **b, t_move *mv, t_strategy *opt)
{
	while (mv->a > 0 && mv->b > 0)
	{
		rr(a, b, 1, opt);
		mv->a--;
		mv->b--;
	}
	while (mv->a < 0 && mv->b < 0)
	{
		rrr(a, b, 1, opt);
		mv->a++;
		mv->b++;
	}
}

static void	apply_rest(t_stack **a, t_stack **b, t_move *mv, t_strategy *opt)
{
	while (mv->a > 0)
	{
		ra(a, 1, opt);
		mv->a--;
	}
	while (mv->a < 0)
	{
		rra(a, 1, opt);
		mv->a++;
	}
	while (mv->b > 0)
	{
		rb(b, 1, opt);
		mv->b--;
	}
	while (mv->b < 0)
	{
		rrb(b, 1, opt);
		mv->b++;
	}
}

void	sort_apply_move(t_stack **a, t_stack **b, t_move mv, t_strategy *opt)
{
	apply_both(a, b, &mv, opt);
	apply_rest(a, b, &mv, opt);
}
