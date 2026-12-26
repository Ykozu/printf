/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykozu <ykozu@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 15:55:40 by ykozu             #+#    #+#             */
/*   Updated: 2026/12/18 16:35:56 by ykozu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putnbr(int nmb)
{
	long long	numb;
	int			len;

	len = 0;
	numb = nmb;
	if (numb < 0)
	{
		write(1, "-", 1);
		numb = -numb;
		len++;
	}
	return (ft_putunsignedint(numb) + len);
}
