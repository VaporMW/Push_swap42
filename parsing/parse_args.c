/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/16 15:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Libera o que ja foi montado antes de encerrar com erro. */
static void	parse_fail(t_stack **a)
{
	ft_free_stack(a);
	ft_error();
}

t_stack	*parse_args(int count, char **args)
{
	t_stack	*a;
	t_stack	*node;
	long	value;
	int		i;

	a = NULL;
	i = 0;
	while (i < count)
	{
		if (!ft_atol_safe(args[i], &value))
			parse_fail(&a);
		node = stack_new((int)value);
		if (node == NULL)
			parse_fail(&a);
		stack_add_back(&a, node);
		i++;
	}
	if (!check_duplicates(a))
		parse_fail(&a);
	return (a);
}
