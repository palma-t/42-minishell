/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_data.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jtoro-ba <jtoro-ba@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 10:57:43 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/06 17:16:30 by jtoro-ba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "memory.h"

void	free_env_str(t_data **data)
{
	int		i;

	i = 0;
	if (!data || !*data || !(*data)->ep)
		return ;
	while ((*data)->ep[i])
	{
		free((*data)->ep[i]);
		i++;
	}
	free((*data)->ep);
}

void	free_env_struct(t_data **data)
{
	t_env	*tmp;

	while ((*data)->env_struct)
	{
		tmp = (*data)->env_struct;
		(*data)->env_struct = (*data)->env_struct->next;
		free(tmp->value);
		free(tmp->name);
		free(tmp);
	}
	(*data)->env_struct = NULL;
}

void	free_data(t_data **data)
{
	if ((*data)->input)
		free((*data)->input);
	if ((*data)->ep)
		free_env_str(data);
	if ((*data)->env_struct)
		free_env_struct(data);
	if ((*data)->cwd)
		free((*data)->cwd);
	if ((*data))
		free((*data));
	*data = NULL;
}
