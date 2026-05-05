/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 16:52:26 by jtoro-ba          #+#    #+#             */
/*   Updated: 2026/02/16 13:27:11 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int			ms_echo(char **args, t_data *data);
static int	echo_flag(char **args, int *i);

//supposes args is null-terminated; if we decide not to null-terminate args,
//then char **args will have to be replaced with t_cmd *cmd, so we can use the
//ac value.
//printf works fine but part of me wants to use write instead...
/*
Write arguments to the output.
*/
int	ms_echo(char **args, t_data *data)
{
	int	i;
	int	n;

	i = 1;
	n = echo_flag(args, &i);
	while (args[i])
	{
		(void)data;
		printf("%s", args[i]);
		if (args[i + 1])
			printf(" ");
		i++;
	}
	if (!n)
		printf("\n");
	return (EXIT_SUCCESS);
}

static int	echo_flag(char **args, int *i)
{
	int	n;
	int	j;

	n = 0;
	while (args[*i] && ft_strncmp("-n", args[*i], 2) == 0)
	{
		j = 2;
		while (args[*i][j] == 'n')
			j++;
		if (args[*i][j])
			break ;
		else
		{
			(*i)++;
			n = 1;
		}
	}
	return (n);
}
