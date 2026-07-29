/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_insertion.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/29 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/29 12:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	last_out_of_place(t_stack *a)
{
	int	pos;
	int	last;
	int	top;

	pos = 0;
	last = -1;
	top = -1;
	while (a != NULL)
	{
		if (a->index > top)
			top = a->index;
		else
			last = pos;
		a = a->next;
		pos++;
	}
	return (last);
}

static void	split_run(t_stack **a, t_stack **b, int last, t_strategy *opt)
{
	int	pos;
	int	top;

	pos = 0;
	top = -1;
	while (pos <= last)
	{
		if ((*a)->index > top)
		{
			top = (*a)->index;
			ra(a, 1, opt);
		}
		else
			pb(a, b, opt);
		pos++;
	}
}

static void	insert_all(t_stack **a, t_stack **b, t_strategy *opt)
{
	t_move	mv;
	int		size_a;

	size_a = stack_size(*a);
	mv.b = 0;
	mv.cost = 0;
	while (*b != NULL)
	{
		mv.a = sort_rot_signed(sort_target_pos(*a, (*b)->index), size_a);
		sort_apply_move(a, b, mv, opt);
		pa(a, b, opt);
		size_a++;
	}
	sort_align(a, opt);
}

void	sort_insertion(t_stack **a, t_stack **b, t_strategy *opt)
{
	int	last;

	if (stack_size(*a) <= 5)
	{
		sort_small(a, b, opt);
		return ;
	}
	last = last_out_of_place(*a);
	if (last < 0)
		return ;
	split_run(a, b, last, opt);
	insert_all(a, b, opt);
}
