/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_shell.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 15:43:45 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:33:00 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"
#include "../include/parser.h"
#include "memory.h"
#include "signals.h"
#include "execution.h"

static char	**init_ep(char **ep);
static char	**copy_ep(char **ep);

/*
The function initializes the data of data struct. 
data == NULL if it doesn't work.
*/
int	init_shell(t_data **data, char **ep)
{
	init_signals();
	(*data) = ft_calloc(1, sizeof(t_data));
	if (!(*data))
		return (err1("initialization error", 0));
	ep = init_ep(ep);
	if (ep == NULL)
		return (err1("initialization error", 0));
	if (!init_env(data, ep))
		return (free_split(ep), err1("initialization error", 0));
	if (!(back_to_str(data)))
		return (free_split(ep), err1("initialization error", 0));
	(*data)->cwd = getcwd(NULL, 0);
	if (!(*data)->cwd)
	{
		perror("getcwd failed");
		(*data)->cwd = ft_strdup("/");
	}
	(*data)->st_in = STDIN_FILENO;
	(*data)->st_out = STDOUT_FILENO;
	(*data)->cmd = NULL;
	(*data)->input = NULL;
	free_split(ep);
	return (1);
}

static char	**init_ep(char **ep)
{
	char	*str;
	int		shlvl;

	if (ep == 0)
		ep = ft_calloc(1, sizeof(char *));
	else
		ep = copy_ep(ep);
	str = getcwd(NULL, 0);
	if (*fetch_from_env("PWD", ep) == NULL)
		ep = update_env("PWD", str, ep);
	if (*fetch_from_env("SHLVL", ep) == NULL)
		ep = update_env("SHLVL", "0", ep);
	shlvl = ft_atoi(env_content("SHLVL", ep));
	free(str);
	str = ft_itoa(shlvl + 1);
	ep = update_env("SHLVL", str, ep);
	free(str);
	return (ep);
}

static char	**copy_ep(char **ep)
{
	int		i;
	char	**ret;

	if (ep == NULL)
		return (NULL);
	i = 0;
	ret = ft_calloc(table_len(ep) + 1, sizeof(char *));
	if (ret == NULL)
		return (NULL);
	while (ep[i])
	{
		ret[i] = ft_strdup(ep[i]);
		i++;
	}
	return (ret);
}
