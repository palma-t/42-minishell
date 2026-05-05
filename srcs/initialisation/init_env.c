/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_env.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/09 13:46:04 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:31:55 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "memory.h"
#include "execution.h"

/*
The function initializes the env struct with all environment
variables, retrieved from main arg '**ep'.
We go from "name=value" to env->name && env->value.
*/
int	init_env(t_data **data, char **ep)
{
	t_env	*tmp;
	t_env	*new;
	int		i;

	i = 0;
	tmp = NULL;
	new = NULL;
	if ((*data)->env_struct)
		free_env_struct(data);
	while (ep[i])
	{
		new = set_new_env(ep[i]);
		if (!new)
			return (err1("initialization error", 0));
		new->next = NULL;
		if (!(*data)->env_struct)
			(*data)->env_struct = new;
		else
			tmp->next = new;
		tmp = new;
		i++;
	}
	return (1);
}

t_env	*set_new_env(char *ep_env)
{
	t_env	*new;
	char	*env_name;

	new = ft_calloc(1, sizeof(t_env));
	if (!new)
		return (NULL);
	env_name = ft_strchr(ep_env, '=');
	if (env_name)
	{
		new->name = ft_substr(ep_env, 0, find_length(ep_env, '='));
		new->value = ft_strdup(env_name + 1);
	}
	else
	{
		new->name = ft_strdup(ep_env);
		new->value = ft_strdup("");
	}
	if (!new->name || !new->value)
		return (free(new), NULL);
	return (new);
}

/*
The function works as ft_strchr, but returning 
a size_t instead of a char.
Used to substr only "name" in "name=value", into env struct.
*/
size_t	find_length(const char *str, char c)
{
	size_t	i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == c)
			return (i);
		i++;
	}
	return (0);
}
