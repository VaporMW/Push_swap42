/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/06 16:09:26 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/16 15:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* complex e adaptive ainda nao existem: por enquanto caem no medium. */
static void	run_strategy(t_all *all)
{
	if (all->strategy == SIMPLE)
		sort_simple(&all->a, &all->b);
	else
		sort_medium(&all->a, &all->b);
}

int	main(int argc, char **argv)
{
	t_all	all;
	int		start;

	if (argc < 2)
		return (0);
	ft_init(&all);
	start = 1;
	if (set_strategy(argv[1], &all.strategy))
		start = 2;
	if (argc - start == 0)
		return (0);
	all.a = parse_args(argc - start, argv + start);
	if (!stack_is_sorted(all.a))
		run_strategy(&all);
	ft_free_all(&all);
	return (0);
}
