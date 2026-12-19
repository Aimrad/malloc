/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putsizet.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: artheon <artheon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 20:35:52 by artheon           #+#    #+#             */
/*   Updated: 2026/12/19 21:25:39 by artheon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "ft_printf.h"

static size_t	count(size_t i)
{
	size_t	count;

	count = 0;
	if (i == 0)
		return (1);
	while (i != 0)
	{
		count++;
		i /= 10;
	}
	return (count);
}

static char	*ft_uitoa(size_t nbr, char *a)
{
	char			c;
	size_t			count_real;

	count_real = count(nbr);
	a[count_real] = '\0';
	if (nbr == 0)
		a[0] = '0';
	while (nbr != 0)
	{
		c = nbr % 10;
		a[--count_real] = (c + '0');
		nbr /= 10;
	}
	return (a);
}

int ft_putsizet(size_t number)
{
	int		digit_count;
	char	a[sizeof(size_t) * CHAR_BIT + 1];
	char	*num;

	num = ft_uitoa(number, a);
	digit_count = ft_putstr(num);
	return (digit_count);
}