/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/29 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/29 12:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

int	main(int argc, char **argv)
{
	t_stack		*stack_a;
	t_stack		*stack_b;
	t_strategy	opt;

	if (argc < 2)
		return (0);
	stack_a = NULL;
	stack_b = NULL;
	sort_init(&opt);
	opt.is_checker = 1;
	stack_init(argc, argv, &stack_a, &opt);
	if (stack_a == NULL)
		return (0);
	checker_run(&stack_a, &stack_b, &opt);
	if (stack_b == NULL && stack_is_sorted(stack_a))
		ft_putstr_fd("OK\n", 1);
	else
		ft_putstr_fd("KO\n", 1);
	stack_free(&stack_a);
	stack_free(&stack_b);
	return (0);
}
