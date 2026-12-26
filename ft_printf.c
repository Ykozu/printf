/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykozu <ykozu@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 15:58:51 by ykozu             #+#    #+#             */
/*   Updated: 2026/12/18 16:52:02 by ykozu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_convert(char c, va_list *ap)
{
	if (c == 'c')
		return (ft_putchar(va_arg(*ap, int)));
	if (c == 's')
		return (ft_putstr(va_arg(*ap, char *)));
	if (c == 'p')
		return (ft_putaddress(va_arg(*ap, void *)));
	if (c == 'd' || c == 'i')
		return (ft_putnbr(va_arg(*ap, int)));
	if (c == 'u')
		return (ft_putunsignedint(va_arg(*ap, unsigned int)));
	if (c == 'x')
		return (ft_putsmall16(va_arg(*ap, unsigned int)));
	if (c == 'X')
		return (ft_putlarge16(va_arg(*ap, unsigned int)));
	if (c == '%')
		return (ft_putpercent());
	return (ft_putchar(c));
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		index;
	int		total_len;

	va_start(ap, format);
	index = 0;
	total_len = 0;
	while (format[index])
	{
		if (format[index] == '%')
		{
			index++;
			if (format[index] == '\0')
				break ;
			total_len += ft_convert(format[index], &ap);
		}
		else
			total_len += ft_putchar(format[index]);
		index++;
	}
	va_end(ap);
	return (total_len);
}
