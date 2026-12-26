/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ykozu <ykozu@student.42tokyo.jp>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 17:30:00 by ykozu             #+#    #+#             */
/*   Updated: 2026/12/18 17:30:00 by ykozu            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stddef.h>
# include <unistd.h>

int	ft_printf(const char *format, ...);
int	ft_putchar(char c);
int	ft_putstr(char *str);
int	ft_putnbr(int nmb);
int	ft_putunsignedint(unsigned long numb);
int	ft_puthex(unsigned long n);
int	ft_putaddress(void *ptr);
int	ft_putsmall16(unsigned int n);
int	ft_putlarge16(unsigned int n);
int	ft_putpercent(void);

#endif
