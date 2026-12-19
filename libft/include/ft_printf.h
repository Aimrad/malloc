/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: artheon <artheon@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/10 05:05:22 by marvin            #+#    #+#             */
/*   Updated: 2026/12/19 21:04:39 by artheon          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <limits.h>
# include <stdint.h>

int		ft_printf(const char *format, ...);
int		formatprint(va_list args, const char *format);
int		ft_putnbr(int nb);
int		ft_putptr(unsigned long long *number);
int		ft_uputnbr(unsigned int nbr);
int		convert_to_hexadecimal(unsigned int number, char format);
int		ft_percent(void);
int		ft_putstr(char *s);
int		ft_putsizet(size_t number);

#endif