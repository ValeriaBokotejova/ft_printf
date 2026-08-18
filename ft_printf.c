/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vbokotej <vbokotej@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/21 13:11:43 by vbokotej          #+#    #+#             */
/*   Updated: 2026/04/19 17:22:29 by vbokotej         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/*
Checks which format specifier was found after '%'
and calls the correct printing function.
It returns the number of characters printed.
c -> print a single character
s -> print a string
i -> print a decimal integer
u -> print unsigned integer
x -> print hexadecimal
X -> print hexadecimal
p -> print pointer address
% -> print percent sign
*/
static int	handle_conversion(char specifier, va_list args)
{
	if (specifier == 'c')
		return (ft_putchar(va_arg(args, int)));
	if (specifier == 's')
		return (ft_putstr(va_arg(args, char *)));
	if (specifier == 'd' || specifier == 'i')
		return (ft_putnbr(va_arg(args, int)));
	if (specifier == 'u')
		return (ft_putnbr_unsigned(va_arg(args, unsigned int)));
	if (specifier == 'x' || specifier == 'X')
		return (ft_putnbr_hexa(va_arg(args, unsigned int), specifier));
	if (specifier == 'p')
		return (ft_putptr(va_arg(args, void *)));
	if (specifier == '%')
		return (ft_putchar('%'));
	return (ft_putchar('%') + ft_putchar(specifier));
}

/*
Reads the format string character by character.
If it sees a normal character, it prints it.
If it sees '%', it handles a format conversion.
*/
int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		total_length;

	va_start(args, format);
	total_length = 0;
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			if (*format)
				total_length += handle_conversion(*format, args);
			else
				return (total_length);
		}
		else
		{
			write(1, format, 1);
			total_length++;
		}
		format++;
	}
	va_end(args);
	return (total_length);
}
