/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_strategy.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 16:00:00 by dieandra          #+#    #+#             */
/*   Updated: 2026/07/28 14:18:26 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	sort_strategy(double disorder, t_stack **stack_a, t_stack **stack_b,
		t_strategy *opt)
{
	if (ft_strncmp(opt->sort_mode, "simple", 7) == 0)
		sort_insertion(stack_a, stack_b, opt);
	else if (ft_strncmp(opt->sort_mode, "medium", 7) == 0)
		sort_chunk(stack_a, stack_b, opt);
	else if (ft_strncmp(opt->sort_mode, "complex", 8) == 0)
		sort_radix(stack_a, stack_b, opt);
	else
		sort_adaptative(disorder, stack_a, stack_b, opt);
}
