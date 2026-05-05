/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 17:49:23 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 15:04:41 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "execution.h"
#include "memory.h"

static int	non_numeric(char *str);
static int	ft_isspace(int c);
static long	ft_atol(const char *nptr);

int	ms_exit(char **args, t_data *data)
{
	long	status;

	(void) data;
	status = EXIT_SUCCESS;
	if (args && args[0] && args[1])
	{
		if (non_numeric(args[1]))
			status = err3("exit", args[1], "numeric argument required", 2);
		else if (args[2])
			return (err2("exit", "too many arguments", 1));
		else
			status = ft_atol(args[1]) % 256;
	}
	close_here_docs(data->cmd, data);
	close(data->fdi);
	close(data->fdo);
	free_shell(&data);
	write(2, "exit\n", 5);
	exit((int) status);
	return (EXIT_FAILURE);
}

/*
Return 1 if STR is not exclusively numeric, else return 0
*/
static int	non_numeric(char *s)
{
	int	i;

	if (s == NULL)
		return (0);
	i = 0;
	if (s[i] == '-' || s[i] == '+')
		i++;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (1);
		i++;
	}
	if (s[0] == '-' && i > 19 && ft_strncmp(s, "-9223372036854775808", 20) > 0)
		return (1);
	if (s[0] == '+' && i > 19 && ft_strncmp(s, "+9223372036854775807", 20) > 0)
		return (1);
	if (i > 18 && ft_strncmp(s, "9223372036854775807", 19) > 0)
		return (1);
	return (0);
}

static int	ft_isspace(int c)
{
	if (c == 32 || (c > 8 && c < 14))
		return (1);
	else
		return (0);
}

static long	ft_atol(const char *nptr)
{
	int		i;
	int		sign;
	long	value;

	i = 0;
	sign = 1;
	value = 0;
	while (ft_isspace(nptr[i]))
		i++;
	if (nptr[i] == '+' || nptr[i] == '-')
	{
		sign = ((nptr[i] == '+') - (nptr[i] == '-'));
		i++;
	}
	while (ft_isdigit(nptr[i]))
	{
		value = 10 * value + (nptr[i] - '0');
		i++;
	}
	return (sign * value);
}
