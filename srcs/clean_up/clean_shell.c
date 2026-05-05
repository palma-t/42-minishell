/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_shell.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 10:51:00 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 12:10:46 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "execution.h"
#include "memory.h"

void	free_token(t_token *token)
{
	t_token	*tmp;

	while (token)
	{
		if (token->content)
			free(token->content);
		tmp = token;
		token = token->next;
		free(tmp);
	}
}

void	free_shell(t_data **data)
{
	if (*data == NULL)
		return ;
	rl_clear_history();
	if ((*data)->cmd)
		free_cmd((*data)->cmd);
	(*data)->cmd = NULL;
	if ((*data))
		free_data(data);
	*data = NULL;
}

void	intermediate_free(t_data *data)
{
	if (data->input)
		free(data->input);
	free_cmd(data->cmd);
	data->cmd = NULL;
}
