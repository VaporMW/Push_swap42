/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atol_safe.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/16 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/16 15:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	parse_sign(const char *s, int *i)
{
	int	sign;

	sign = 1;
	if (s[*i] == '+' || s[*i] == '-')
	{
		if (s[*i] == '-')
			sign = -1;
		(*i)++;
	}
	return (sign);
}

/*
** Converte a string pra long recusando lixo e estouro de int.
** O lado negativo aceita 1 a mais (INT_MIN e -2147483648).
** Devolve 1 em caso de sucesso, 0 em qualquer erro.
*/
int	ft_atol_safe(const char *s, long *out)
{
	long	res;
	int		sign;
	int		i;

	if (s == NULL || s[0] == '\0')
		return (0);
	i = 0;
	sign = parse_sign(s, &i);
	if (s[i] == '\0')
		return (0);
	res = 0;
	while (s[i] != '\0')
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		res = res * 10 + (s[i] - '0');
		if (res > (long)INT_MAX + (sign == -1))
			return (0);
		i++;
	}
	*out = res * sign;
	return (1);
}
