/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_text.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 17:08:28 by jtoro-ba          #+#    #+#             */
/*   Updated: 2025/09/16 15:09:41 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_printchar(char c, t_args *wargs, int *j)
{
	if (wargs->fmw)
	{
		if (wargs->l_ad)
			ft_writemove(c, j, wargs->fd);
		while (wargs->fmw > 1)
		{
			ft_writemove(' ', j, wargs->fd);
			(wargs->fmw)--;
		}
		if (!wargs->l_ad)
			ft_writemove(c, j, wargs->fd);
	}
	else
		ft_writemove(c, j, wargs->fd);
}

ssize_t	ft_putnstr(char *s, size_t n, t_args *wargs)
{
	if (s == NULL && n > 5)
		return (write(wargs->fd, "(null)", 6));
	else if (s == NULL)
		return (0);
	else
		return (write(wargs->fd, s, n));
}

//prec 0?

void	ft_printstr(char *s, t_args *wargs, int *j)
{
	size_t	i;
	size_t	len;

	if (s == NULL)
		len = 6;
	else
		len = ft_strlen(s);
	if (wargs->has_prec && len > (size_t)wargs->prec)
		len = (size_t)wargs->prec;
	if (wargs->has_prec && s == NULL && wargs->prec < 6)
		len = 0;
	i = len;
	if (wargs->l_ad)
		(*j) += (int)ft_putnstr(s, len, wargs);
	while (i++ < (size_t)(wargs->fmw))
		ft_writemove(' ', j, wargs->fd);
	if (!wargs->l_ad)
		(*j) += (int)ft_putnstr(s, len, wargs);
}
