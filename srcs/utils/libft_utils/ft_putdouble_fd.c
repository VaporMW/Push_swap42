/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putdouble_fd.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dieandra <dieandra@student.42sp.org.br>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 16:00:00 by dieandra          #+#    #+#             */
/*   Updated: 2026/07/29 12:00:00 by marcde-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_putdouble_fd(double n, int precision, int fd)
{
	long	int_part;
	double	frac_part;
	int		digits;

	if (n < 0)
	{
		write(fd, "-", 1);
		n = -n;
	}
	digits = precision;
	frac_part = 0.5;
	while (digits-- > 0)
		frac_part /= 10;
	n += frac_part;
	int_part = (long)n;
	ft_putnbr_long_fd(int_part, fd);
	write(fd, ".", 1);
	frac_part = n - (double)int_part;
	while (precision-- > 0)
	{
		frac_part *= 10;
		int_part = (long)frac_part;
		ft_putnbr_long_fd(int_part, fd);
		frac_part -= (double)int_part;
	}
}
