/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_hex.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 12:07:01 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/09/16 15:07:07 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

ssize_t	ft_putnbr_h(unsigned int hex, char x, t_args *wargs)
{
	ssize_t	bc;
	char	c;

	bc = 0;
	if (wargs->has_prec && wargs->prec == 0 && hex == 0)
		return (bc);
	if (hex > 15)
		bc += ft_putnbr_h(hex / 16, x, wargs);
	if (hex % 16 > 9)
		c = (hex % 16) - 10 + x - ('x' - 'a');
	else
		c = (hex % 16) + '0';
	bc += write(wargs->fd, &c, 1);
	return (bc);
}

int	ft_digits_h(unsigned int hex)
{
	if (hex < 16)
		return (1);
	return (1 + ft_digits_h(hex / 16));
}

ssize_t	ft_putprefix(char x, t_args *wargs)
{
	write(wargs->fd, "0", 1);
	write(wargs->fd, &x, 1);
	return (2);
}

ssize_t	ft_hex_prepad(t_args *wargs, int fmw_pad, int prec_pad, char x)
{
	ssize_t	bc;

	bc = 0;
	if (!wargs->l_ad && wargs->pad == ' ')
	{	
		while (fmw_pad-- > 0)
			bc += write(wargs->fd, " ", 1);
	}
	if (wargs->altf && (wargs->pad == '0' || wargs->has_prec) && x)
			bc += ft_putprefix(x, wargs);
	if (!wargs->l_ad && wargs->pad == '0')
	{
		while (fmw_pad-- > 0)
			bc += write(wargs->fd, "0", 1);
	}
	if (wargs->altf && !wargs->has_prec && wargs->pad == ' ' && x)
		bc += ft_putprefix(x, wargs);
	while (prec_pad-- > 0)
		bc += write(wargs->fd, "0", 1);
	return (bc);
}

void	ft_printhex(unsigned hex, t_args *wargs, int *j, char x)
{
	int	fmw_pad;
	int	prec_pad;

	prec_pad = ft_prec_pad(hex, wargs);
	fmw_pad = ft_fmw_pad(hex, wargs);
	if (hex == 0)
		x = 0;
	(*j) += (int)ft_hex_prepad(wargs, fmw_pad, prec_pad, x);
	(*j) += (int)ft_putnbr_h(hex, x, wargs);
	if (wargs->fmw && wargs->l_ad)
	{
		while (fmw_pad-- > 0)
			ft_writemove(' ', j, wargs->fd);
	}
}
