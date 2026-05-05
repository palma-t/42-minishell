/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handling.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 15:23:04 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/09/16 15:02:30 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_writemove(char c, int *j, int fd)
{
	write(fd, &c, 1);
	*j = *j + 1;
	return (1);
}

int	ft_valid(const char *str, int *i, t_args *wargs)
{
	const int (bag) = (const int)(*i)++;
	ft_bzero(wargs, sizeof(t_args));
	while (ft_strchr("-+ 0#", str[*i]))
	{
		ft_flags(wargs, str[*i]);
		(*i)++;
	}
	if (ft_isdigit(str[*i]))
		wargs->fmw = ft_atoif(str, i);
	if (str[(*i)] == '.')
	{
		(*i)++;
		wargs->prec = ft_atoif(str, i);
		wargs->has_prec = (wargs->prec >= 0);
	}
	if (ft_strchr("%cspdiuxX", str[*i]))
	{
		wargs->conv = str[(*i)++];
		return (1);
	}
	else
	{
		(*i) = (int)bag;
		return (0);
	}
}

void	ft_printnext(va_list *pargs, int *j, t_args *wargs)
{	
	if (!wargs->pad || wargs->has_prec)
		wargs->pad = ' ';
	if (wargs->conv == '%')
		ft_writemove('%', j, wargs->fd);
	else if (wargs->conv == 'c')
		ft_printchar((char)va_arg(*pargs, int), wargs, j);
	else if (wargs->conv == 's')
		ft_printstr(va_arg(*pargs, char *), wargs, j);
	else if (wargs->conv == 'p')
		ft_printptr(va_arg(*pargs, uintptr_t), wargs, j);
	else if (wargs->conv == 'i' || wargs->conv == 'd')
		ft_printnbr((long)va_arg(*pargs, int), wargs, j);
	else if (wargs->conv == 'u')
		ft_printnbr((long)va_arg(*pargs, unsigned), wargs, j);
	else if (wargs->conv == 'x' || wargs->conv == 'X')
		ft_printhex(va_arg(*pargs, unsigned), wargs, j, wargs->conv);
}

int	ft_atoif(const char *str, int *i)
{
	int	sign;
	int	value;

	sign = 1;
	value = 0;
	if (str[*i] == '+' || str[*i] == '-')
	{
		sign = ((str[*i] == '+') - (str[*i] == '-'));
		(*i)++;
	}
	while (ft_isdigit((int) str[*i]))
	{
		value = 10 * value + (str[*i] - '0');
		(*i)++;
	}
	return (sign * value);
}

void	ft_flags(t_args *wargs, char c)
{
	if (c == '-')
		(wargs)->l_ad = 1;
	if (c == ' ' && (wargs->sign) != '+')
		(wargs)->sign = ' ';
	if (c == '+')
		(wargs)->sign = '+';
	if (c == '0')
		(wargs)->pad = '0';
	if (c == '#')
		(wargs)->altf = 1;
}
