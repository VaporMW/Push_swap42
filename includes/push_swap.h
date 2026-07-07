/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marcde-c <marcde-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/06 by marcde-c                 #+#    #+#             */
/*   Updated: 2026/07/06 by marcde-c                ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_stack
{
	int				value;
	int				index;
	struct s_stack	*next;
}	t_stack;

typedef enum e_strategy
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE
}	t_strategy;

typedef struct s_bench
{
	int		op_count;
	double	disorder;
	double	time_elapsed;
}	t_bench;

typedef struct s_all
{
	t_stack		*a;
	t_stack		*b;
	t_strategy	strategy;
	t_bench		bench;
}	t_all;

/* init / free / error */
void	ft_error(void);
void	ft_init(t_all *all);
void	ft_free_stack(t_stack **stack);
void	ft_free_all(t_all *all);

/* stack utils */
t_stack	*stack_new(int value);
void	stack_add_back(t_stack **stack, t_stack *new_node);
int		stack_size(t_stack *stack);

/* operations */
void	pa(t_stack **a, t_stack **b);
void	pb(t_stack **a, t_stack **b);
void	sa(t_stack **a, int print);
void	sb(t_stack **b, int print);
void	ss(t_stack **a, t_stack **b, int print);
void	ra(t_stack **a, int print);
void	rb(t_stack **b, int print);
void	rr(t_stack **a, t_stack **b, int print);
void	rra(t_stack **a, int print);
void	rrb(t_stack **b, int print);
void	rrr(t_stack **a, t_stack **b, int print);

/* parsing */
int		validate_args(int argc, char **argv);
t_stack	*parse_args(int argc, char **argv);

/* sort */
void	sort_small(t_stack **a, t_stack **b);

#endif
