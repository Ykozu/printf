/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putunsignedint.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykozu <ykozu@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 16:28:36 by ykozu             #+#    #+#             */
/*   Updated: 2026/12/18 16:35:21 by ykozu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putunsignedint(unsigned long numb)
{
	char	c;
	int		len;

	len = 0;
	if (numb >= 10)
		len += ft_putunsignedint(numb / 10);
	c = numb % 10 + '0';
	write(1, &c, 1);
	return (len + 1);
}
