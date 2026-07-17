/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/13 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/16 15:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** O ultimo vira o topo. O laco para no penultimo no (olha dois
** passos a frente): e ele quem solta o ultimo e vira o novo fim.
*/
void	rra(t_stack **a, int print)
{
	t_stack	*second_last;
	t_stack	*last;

	if (*a == NULL || (*a)->next == NULL)
		return ;
	second_last = *a;
	while (second_last->next->next != NULL)
		second_last = second_last->next;
	last = second_last->next;
	second_last->next = NULL;
	last->next = *a;
	*a = last;
	if (print)
		write(1, "rra\n", 4);
}

/* Espelho de rra, na stack b. */
void	rrb(t_stack **b, int print)
{
	t_stack	*second_last;
	t_stack	*last;

	if (*b == NULL || (*b)->next == NULL)
		return ;
	second_last = *b;
	while (second_last->next->next != NULL)
		second_last = second_last->next;
	last = second_last->next;
	second_last->next = NULL;
	last->next = *b;
	*b = last;
	if (print)
		write(1, "rrb\n", 4);
}

/* rra + rrb contando como uma unica operacao. */
void	rrr(t_stack **a, t_stack **b, int print)
{
	rra(a, 0);
	rrb(b, 0);
	if (print)
		write(1, "rrr\n", 4);
}
