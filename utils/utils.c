/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/16 15:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Da a cada no a posicao que ele teria na ordem crescente (0 = menor).
** Os sorts passam a comparar indices, entao numeros negativos ou
** valores muito distantes deixam de importar.
*/
void	assign_index(t_stack *stack)
{
	t_stack	*cur;
	t_stack	*runner;
	int		idx;

	cur = stack;
	while (cur != NULL)
	{
		idx = 0;
		runner = stack;
		while (runner != NULL)
		{
			if (runner->value < cur->value)
				idx++;
			runner = runner->next;
		}
		cur->index = idx;
		cur = cur->next;
	}
}
