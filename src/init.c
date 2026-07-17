/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/07 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/16 15:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Struct em C nasce com lixo de memoria, entao tudo comeca zerado.
** ADAPTIVE e o default do subject quando nenhuma flag e passada.
*/
void	ft_init(t_all *all)
{
	all->a = NULL;
	all->b = NULL;
	all->strategy = ADAPTIVE;
	all->bench.op_count = 0;
	all->bench.disorder = 0.0;
	all->bench.time_elapsed = 0.0;
}
