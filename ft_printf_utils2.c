/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils2.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vbokotej <vbokotej@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/14 19:50:51 by vbokotej          #+#    #+#             */
/*   Updated: 2026/04/16 20:57:04 by vbokotej         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putchar(char c)
{
	return (write(1, &c, 1));
}

/*
Internal helper: write an unsigned long in lowercase 
hexadecimal (for pointers).
It divides the number by 16 to get the digits from left to right,
then prints each digit using a hex table (0-9, a-f).
*/
static int	ft_putnbr_hexa_ptr(unsigned long n)
{
	int		length;
	char	c;
	char	*base;

	length = 0;
	base = "0123456789abcdef";
	if (n >= 16)
		length += ft_putnbr_hexa_ptr(n / 16);
	c = base[n % 16];
	length += write(1, &c, 1);
	return (length);
}

/* Write a pointer address in hexadecimal, starting with "0x" */
int	ft_putptr(void *pointer)
{
	unsigned long	address;
	int				length;

	if (!pointer)
		return (ft_putstr("(nil)"));
	address = (unsigned long)pointer;
	length = write(1, "0x", 2);
	length += ft_putnbr_hexa_ptr(address);
	return (length);
}

/* Return the length of a string; returns 0 if string is null */
size_t	ft_strlen(const char *str)
{
	size_t	length;

	length = 0;
	if (!str)
		return (0);
	while (str[length])
		length++;
	return (length);
}
