/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printf.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/02 13:53:54 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/01/23 15:02:30 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf(const char *str, ...)
{
	va_list	args;
	int		ret;

	va_start(args, str);
	ret = ft_dprintf(1, str, args);
	va_end (args);
	return (ret);
}

int	ft_dprintf(int fd, const char *str, ...)
{
	va_list	args;
	int		i;
	int		j;
	t_args	*wargs;

	if (str == NULL)
		return (-1);
	va_start(args, str);
	i = 0;
	j = 0;
	wargs = (t_args *)ft_calloc(1, sizeof(t_args));
	if (wargs == NULL)
		return (-1);
	wargs->fd = fd;
	while (str[i])
	{
		if (str[i] != '%' || !ft_valid(str, &i, wargs))
			i += ft_writemove(str[i], &j, wargs->fd);
		else
			ft_printnext(&args, &j, wargs);
	}
	va_end (args);
	free(wargs);
	return (j);
}
