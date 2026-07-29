/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/29 12:00:00 by marcde-c          #+#    #+#             */
/*   Updated: 2026/07/29 14:56:24 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHECKER_BONUS_H
# define CHECKER_BONUS_H

# include "push_swap.h"

# define CHECKER_LINE_MAX 8

int					checker_read_line(char *line, int size);
int					checker_apply(char *op, t_stack **a, t_stack **b,
						t_strategy *opt);
void				checker_run(t_stack **a, t_stack **b, t_strategy *opt);

#endif
