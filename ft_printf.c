/* ************************************************************************** */
/*                                                                            */
/*                                                       :::      ::::::::    */
/*   ft_printf.c                                       :+:      :+:    :+:    */
/*                                                   +:+ +:+         +:+      */
/*   By: ykozu <username@student.42tokyo.jp>       #+#  +:+       +#+         */
/*                                               +#+#+#+#+#+   +#+            */
/*   Created: 2026/11/26 15:58:51 by ykozu            #+#    #+#              */
/*   Updated: 2026/12/26 16:21:29 by ykozu           ###   ########.fr        */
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
	ft_putchar('%');
	return (ft_putchar(c) + 1);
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
			{
				va_end(ap);
				return (-1);
			}
			total_len += ft_convert(format[index], &ap);
		}
		else
			total_len += ft_putchar(format[index]);
		index++;
	}
	va_end(ap);
	return (total_len);
}
//#include <stdio.h>
//#include <limits.h>

//static void	check(int r1, int r2)
//{
//	printf("返り値: 本家=%d 自作=%d  %s\n\n", r1, r2,
//		r1 == r2 ? "OK" : "NG <<<<<<<<");
//}

//int	main(void)
//{
//	int		r1;
//	int		r2;
//	int		x;
//	char	*null_str;

//	null_str = NULL;
//	r1 = printf("[%c|%s|%d|%i|%u|%x|%X|%%]\n", 'A', "abc", -42, 42,
//		3000000000u, 255, 255);
//	fflush(stdout);
//	r2 = ft_printf("[%c|%s|%d|%i|%u|%x|%X|%%]\n", 'A', "abc", -42, 42,
//		3000000000u, 255, 255);
//	check(r1, r2);
//	r1 = printf("[%d %d %u]\n", INT_MIN, INT_MAX, UINT_MAX);
//	fflush(stdout);
//	r2 = ft_printf("[%d %d %u]\n", INT_MIN, INT_MAX, UINT_MAX);
//	check(r1, r2);
//	r1 = printf("[%p %p]\n", (void *) & x, (void *) NULL);
//	fflush(stdout);
//	r2 = ft_printf("[%p %p]\n", (void *) & x, (void *) NULL);
//	check(r1, r2);
//	r1 = printf("[%s] [%s]\n", null_str, "");
//	fflush(stdout);
//	r2 = ft_printf("[%s] [%s]\n", null_str, "");
//	check(r1, r2);
//	r1 = printf("[%x %X %x]\n", 0, UINT_MAX, 3054);
//	fflush(stdout);
//	r2 = ft_printf("[%x %X %x]\n", 0, UINT_MAX, 3054);
//	check(r1, r2);
//	return (0);
//}
