/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_to_str.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 15:02:16 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/11 16:48:13 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"
#include "parser.h"
#include "memory.h"

/*
The function gets env struct into an array of strings,
inside data struct
*/
int	back_to_str(t_data **data)
{
	int		size;

	size = ft_envsize((*data)->env_struct);
	if (!size)
		return (0);
	if ((*data)->ep)
		free_env_str(data);
	(*data)->ep = ft_calloc(size + 1, sizeof(char *));
	if (!(*data)->ep)
		return (0);
	if (!copy_env(size, data))
		return (free_env_str(data), 0);
	(*data)->ep[size] = NULL;
	return (1);
}

int	copy_env(int size, t_data **data)
{
	char	*tmp_name;
	char	*tmp_value;
	t_env	*tmp_env;
	int		i;

	i = 0;
	tmp_env = (*data)->env_struct;
	while (i < size && tmp_env)
	{
		tmp_name = ft_strjoin(tmp_env->name, "=");
		if (!tmp_name)
			return (0);
		if (tmp_env->value)
			tmp_value = ft_strjoin(tmp_name, tmp_env->value);
		else
			tmp_value = ft_strdup(tmp_name);
		free(tmp_name);
		if (!tmp_value)
			return (0);
		(*data)->ep[i] = tmp_value;
		tmp_env = tmp_env->next;
		i++;
		(*data)->ep[i] = NULL;
	}
	return (1);
}

/*
The function allows us to know the size to malloc
from data->env_struct,
for data->env_str
*/
int	ft_envsize(t_env *lst)
{
	int	count;

	count = 0;
	while (lst)
	{
		count++;
		lst = lst->next;
	}
	return (count);
}
