/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_decimal.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/14 12:07:04 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/09/16 15:04:36 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

ssize_t	ft_putnbr_u(long n, t_args *wargs)
{
	ssize_t	bc;
	char	c;

	bc = 0;
	if (wargs->has_prec && wargs->prec == 0 && n == 0)
		return (bc);
	if (n < 0)
		n = -n;
	if (n > 9)
		bc += ft_putnbr_u(n / 10, wargs);
	c = (n % 10) + '0';
	bc += write(wargs->fd, &c, 1);
	return (bc);
}

int	ft_digits_u(long n)
{
	if (n < 0)
		n = -n;
	if (n < 10)
		return (1);
	return (1 + ft_digits_u(n / 10));
}

int	ft_prec_pad(long n, t_args *wargs)
{
	int	digits;

	if (ft_strchr("iud", wargs->conv))
		digits = ft_digits_u(n);
	else
		digits = ft_digits_h(n);
	return (wargs->prec - digits);
}

int	ft_fmw_pad(long n, t_args *wargs)
{
	int	digits;

	if (ft_strchr("iud", wargs->conv))
		digits = ft_digits_u(n);
	else
		digits = ft_digits_h(n);
	if (wargs->prec > digits)
		digits = wargs->prec;
	if (wargs->prec == 0 && wargs->has_prec && n == 0)
		digits = 0;
	if (wargs->fmw && wargs->sign && ft_strchr("iud", wargs->conv))
		return (wargs->fmw - digits - 1);
	if (wargs->fmw && wargs->altf && ft_strchr("xX", wargs->conv) && n)
		return (wargs->fmw - digits - 2);
	return (wargs->fmw - digits);
}

void	ft_printnbr(long n, t_args *wargs, int *j)
{
	int	fmw_pad;
	int	prec_pad;

	if (n < 0)
		wargs->sign = '-';
	prec_pad = ft_prec_pad(n, wargs);
	fmw_pad = ft_fmw_pad(n, wargs);
	if (((n >= 0 && wargs->sign) || n < 0) && (wargs->pad == '0'))
		ft_writemove(wargs->sign, j, wargs->fd);
	if (wargs->fmw && !wargs->l_ad)
	{
		while (fmw_pad-- > 0)
			ft_writemove(wargs->pad, j, wargs->fd);
	}
	if (((n >= 0 && wargs->sign) || n < 0) && (wargs->pad == ' '))
		ft_writemove(wargs->sign, j, wargs->fd);
	while (prec_pad-- > 0)
		ft_writemove('0', j, wargs->fd);
	(*j) += (int)ft_putnbr_u(n, wargs);
	if (wargs->fmw && wargs->l_ad)
	{
		while (fmw_pad-- > 0)
			ft_writemove(' ', j, wargs->fd);
	}
}
