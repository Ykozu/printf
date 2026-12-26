/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putaddress.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykozu <ykozu@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 17:34:19 by ykozu             #+#    #+#             */
/*   Updated: 2026/12/14 18:17:46 by ykozu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_puthex(unsigned long n)
{
	char	c;
	int		len;

	len = 0;
	if (n >= 16)
		len += ft_puthex(n / 16);
	c = n % 16;
	if (c <= 9)
		c = c + '0';
	else
		c = c - 10 + 'a';
	write(1, &c, 1);
	return (len + 1);
}

int	ft_putaddress(void *ptr)
{
	unsigned long	numb;

	if (ptr == NULL)
		return (ft_putstr("(nil)"));
	ft_putstr("0x");
	numb = (unsigned long) ptr;
	return (ft_puthex(numb) + 2);
}
