/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cmd_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 15:21:43 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:24:44 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "memory.h"
#include "execution.h"

/*
The function creates a new command by iterating
through t_token and stops when token_tmp is NULL
or when finding a PIPE
*/
t_cmd	*set_new_cmd(t_token **token_tmp)
{
	t_cmd	*new;

	new = ft_calloc(1, sizeof(t_cmd));
	if (!new)
		return (NULL);
	new->content = NULL;
	new->ac = 0;
	new->redir = NULL;
	new->type = CMD;
	if ((*token_tmp)->type == PIPE)
	{
		new->type = PIPE;
		(*token_tmp) = (*token_tmp)->next;
	}
	else
	{
		while ((*token_tmp) && (*token_tmp)->type != PIPE)
		{
			if (!add_data(new, token_tmp))
				return (free_cmd(new), NULL);
			(*token_tmp) = (*token_tmp)->next;
		}
	}
	new->next = NULL;
	return (new);
}

/*
This function adds a new str into cmd->**content and puts NULL inside
the last element
It also updates cmd->ac
*/
int	add_to_content(t_cmd *cmd, char *word)
{
	char	**new_content;
	int		i;

	i = 0;
	new_content = ft_calloc(cmd->ac + 2, sizeof(char *));
	if (!new_content)
		return (err1("allocation error", 0));
	while (i < cmd->ac)
	{
		new_content[i] = cmd->content[i];
		i++;
	}
	new_content[cmd->ac] = ft_strdup(word);
	if (!new_content[cmd->ac])
		return (err1("allocation error", 0));
	new_content[cmd->ac + 1] = NULL;
	if (cmd->content)
		free(cmd->content);
	cmd->content = new_content;
	cmd->ac++;
	return (1);
}

t_redir	*get_redir(t_token *token)
{
	t_redir	*rd;

	rd = (t_redir *)ft_calloc(1, sizeof(t_redir));
	if (rd == NULL)
		return (NULL);
	rd->fd = -1;
	rd->ac = 1;
	rd->next = NULL;
	rd->type = token->type;
	if (token->next)
		rd->expand = (token->next->quoted == NONE);
	rd->target = (char **)ft_calloc(2, sizeof(char *));
	if (rd->target == NULL)
		return (NULL);
	if (token->next)
		rd->target[0] = ft_strdup(token->next->content);
	if (rd->target[0] == NULL)
		return (free(rd->target), free(rd), NULL);
	return (rd);
}

/* 
The function adds data to one cmd node:
words in cmd->content / redirections inside cmd->redir
*/
int	add_data(t_cmd *new, t_token **token)
{
	t_redir	*rd;
	t_redir	*read;

	if ((*token)->type == WORD)
	{
		if (!add_to_content(new, (*token)->content))
			return (0);
	}
	else
	{
		rd = get_redir(*token);
		if (!rd)
			return (err1("allocation error", 0));
		if (!new->redir)
			new->redir = rd;
		else
		{
			read = new->redir;
			while (read && read->next)
				read = read->next;
			read->next = rd;
		}
		(*token) = (*token)->next;
	}
	return (1);
}
