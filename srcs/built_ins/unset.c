/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 15:34:42 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:28:23 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "execution.h"

//void	remove_env(t_data *data, t_env **tmp, char *var);
static int	unset_one(char *arg, t_data *data);

int	ms_unset(char **args, t_data *data)
{
	int	i;
	int	status;

	if (args == NULL || args[0] == NULL || args[1] == NULL)
		return (EXIT_SUCCESS);
	i = 1;
	status = 0;
	while (args[i])
	{
		status = (status || unset_one(args[i], data));
		i++;
	}
	if (!init_env(&data, data->ep))
		err2("unset", "malloc error", 1);
	return (status);
}

static int	unset_one(char *arg, t_data *data)
{
	char	**pin;
	char	**new;
	int		i;

	pin = fetch_from_env(arg, data->ep);
	if (*pin == NULL)
		return (EXIT_SUCCESS);
	new = (char **)ft_calloc(table_len(data->ep), sizeof(char *));
	if (new == NULL)
		return (err3("unset", arg, "could not be unset", EXIT_FAILURE));
	i = 0;
	while (data->ep + i && data->ep + i != pin)
	{
		new[i] = data->ep[i];
		i++;
	}
	while (data->ep[i + 1])
	{
		new[i] = data->ep[i + 1];
		i++;
	}
	free(*pin);
	free(data->ep);
	data->ep = new;
	return (EXIT_SUCCESS);
}
