/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putlarge16.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykozu <ykozu@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 17:00:00 by ykozu             #+#    #+#             */
/*   Updated: 2026/12/18 17:00:00 by ykozu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putlarge16(unsigned int n)
{
	char	c;
	int		len;

	len = 0;
	if (n >= 16)
		len += ft_putlarge16(n / 16);
	c = n % 16;
	if (c <= 9)
		c = c + '0';
	else
		c = c - 10 + 'A';
	write(1, &c, 1);
	return (len + 1);
}
