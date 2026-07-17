/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_duplicates.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/16 15:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Compara cada valor com todos os que vem depois dele. */
int	check_duplicates(t_stack *a)
{
	t_stack	*runner;

	while (a != NULL)
	{
		runner = a->next;
		while (runner != NULL)
		{
			if (runner->value == a->value)
				return (0);
			runner = runner->next;
		}
		a = a->next;
	}
	return (1);
}
