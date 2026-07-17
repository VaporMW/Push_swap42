/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_args.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/16 15:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_same(const char *a, const char *b)
{
	int	i;

	i = 0;
	while (a[i] != '\0' && b[i] != '\0' && a[i] == b[i])
		i++;
	return (a[i] == b[i]);
}

/*
** Devolve 1 se o argumento e uma flag de estrategia valida.
** Flag desconhecida comecando com "--" e erro; numero devolve 0.
*/
int	set_strategy(char *arg, t_strategy *strategy)
{
	if (ft_same(arg, "--simple"))
		*strategy = SIMPLE;
	else if (ft_same(arg, "--medium"))
		*strategy = MEDIUM;
	else if (ft_same(arg, "--complex"))
		*strategy = COMPLEX;
	else if (ft_same(arg, "--adaptive"))
		*strategy = ADAPTIVE;
	else if (arg[0] == '-' && arg[1] == '-')
		ft_error();
	else
		return (0);
	return (1);
}
