/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vbokotej <vbokotej@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/14 15:59:23 by vbokotej          #+#    #+#             */
/*   Updated: 2026/04/14 13:42:26 by vbokotej         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/* Write a string to stdout. If the string is null, prints "(null)".
Returns the total number of characters printed */
int	ft_putstr(char *str)
{
	int	length;

	length = 0;
	if (!str)
		str = "(null)";
	while (*str)
	{
		write(1, str, 1);
		str++;
		length++;
	}
	return (length);
}

/* Write a signed integer to stdout. Returns number of characters written */
int	ft_putnbr(int n)
{
	int		length;
	char	c;

	length = 0;
	if (n == -2147483648)
		return (write(1, "-2147483648", 11));
	if (n < 0)
	{
		length += write(1, "-", 1);
		n = -n;
	}
	if (n > 9)
	{
		length += ft_putnbr(n / 10);
		length += ft_putnbr(n % 10);
	}
	else
	{
		c = n + '0';
		length += write(1, &c, 1);
	}
	return (length);
}

/* Write an unsigned integer to stdout. Returns number of characters written */
int	ft_putnbr_unsigned(unsigned int n)
{
	int		length;
	char	c;

	length = 0;
	if (n >= 10)
	{
		length += ft_putnbr_unsigned(n / 10);
	}
	c = (n % 10) + '0';
	length += write(1, &c, 1);
	return (length);
}

/* Write an unsigned integer in hexadecimal (lowercase or uppercase) */
int	ft_putnbr_hexa(unsigned int n, char format)
{
	int		length;
	char	c;
	char	*base;

	if (format == 'x')
		base = "0123456789abcdef";
	else
		base = "0123456789ABCDEF";
	length = 0;
	if (n >= 16)
		length += ft_putnbr_hexa(n / 16, format);
	c = base[n % 16];
	length += write(1, &c, 1);
	return (length);
}
