/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_parse_args.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 16:00:00 by dieandra          #+#    #+#             */
/*   Updated: 2026/07/28 14:49:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	parser_error_exit(char **arr, t_stack *stack_a)
{
	t_stack	*next;

	parser_free(arr);
	while (stack_a)
	{
		next = stack_a->next;
		free(stack_a);
		stack_a = next;
	}
	write(2, "Error\n", 6);
	exit(1);
}

char	**parser_parse_args(char *arg, t_stack *stack_a, t_strategy *opt)
{
	char	**dst;

	dst = ft_split(arg, ' ');
	if (dst != NULL && parser_check_fmt_and_flags(dst, opt)
		&& parser_check_dup_and_limits(stack_a, dst))
		return (dst);
	parser_error_exit(dst, stack_a);
	return (NULL);
}
