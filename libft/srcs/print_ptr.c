/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_ptr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 11:29:58 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/09/16 15:08:47 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_digits_ptr(uintptr_t hex)
{
	if (hex < 16)
		return (1);
	return (1 + ft_digits_ptr(hex / 16));
}

/* void	ft_putptr(void *pointer)
{
	unsigned char	*bytes;
	char			c;
	int				i;

	i = 0;
	bytes = (unsigned char *)pointer;
	write(1, "0x", 2);
	while (i < 14)
	{
		c = ft_ctoh(bytes[i] / 16);
		write(1, &c, 1);
		c = ft_ctoh(bytes[i] % 16);
		write(1, &c, 1);
		i++;
	}
} */

int	ft_putptr(uintptr_t hex, t_args *wargs)
{
	char	c;
	int		bc;

	bc = 0;
	if (hex > 15)
		bc += ft_putptr(hex / 16, wargs);
	if (hex % 16 > 9)
		c = (hex % 16) - 10 + 'a';
	else
		c = (hex % 16) + '0';
	bc += write(wargs->fd, &c, 1);
	return (bc);
}

void	ft_printptr(uintptr_t pointer, t_args *wargs, int *j)
{
	int	i;
	int	len;

	i = 0;
	len = ft_digits_ptr(pointer) + 2;
	if (pointer == 0)
		len = 5;
	if (!wargs->l_ad)
	{
		while (i++ < wargs->fmw - len)
			(*j) += write(wargs->fd, " ", 1);
	}
	if (pointer == 0)
		(*j) += write(wargs->fd, "(nil)", 5);
	else
	{
		(*j) += write(wargs->fd, "0x", 2);
		(*j) += ft_putptr(pointer, wargs);
	}
	if (wargs->l_ad)
	{
		while (i++ < wargs->fmw - len)
			(*j) += write(wargs->fd, " ", 1);
	}
}

/* void	ft_printptr(void *pointer, t_args *wargs, int *j)
{
	int	i;

	i = 0;
	if (wargs->l_ad)
		ft_putptr(pointer);
	while (i++ < wargs->fmw - 14)
		write(1, " ", 1);
	if (!wargs->l_ad)
		ft_putptr(pointer);
	(*j) += 14;
} */
