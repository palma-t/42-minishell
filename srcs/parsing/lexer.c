/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 15:42:16 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 13:53:51 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "memory.h"

/*
The function uses the input to create cmd struct,
remove the quotes inside once cmd->quoted is set
and expands when needed.
*/
t_cmd	*str_to_cmds(char *s, t_data **data)
{
	t_token	*token;
	t_cmd	*cmd;

	token = get_token(s);
	if (!token)
		return (free_token(token), empty_cmd());
	if (!expand(&token, data))
		return (free_token(token), NULL);
	if (!remove_quotes(&token))
		return (free_token(token), NULL);
	if (!check_tokens(token))
		return (free_token(token), empty_cmd());
	cmd = get_cmds(token);
	if (!cmd)
		return (free_token(token), NULL);
	if (token)
		free_token(token);
	cmd = get_tree(cmd);
	return (cmd);
}

/*
The function gets the input into a linked list
of tokens, keeping quotes and $VAR
*/
t_token	*get_token(char *s)
{
	int		i;
	char	*elmt;
	t_token	*tmp;
	t_token	*token;

	i = 0;
	tmp = NULL;
	token = NULL;
	while (s[i])
	{
		while (s[i] == ' ')
			i++;
		if (!s[i])
			break ;
		elmt = get_elmt(s, &i);
		if (!elmt)
			return (free_token(token), NULL);
		if (!add_token_node(&token, elmt, &tmp))
			return (free(elmt), free_token(token), NULL);
		free(elmt);
	}
	token->removed = 0;
	return (token);
}

int	add_token_node(t_token **token, char *elmt, t_token **tmp)
{
	t_token	*new;

	new = set_token_data(elmt);
	if (!new)
		return (0);
	new->left = *tmp;
	if (!*token)
		*token = new;
	if (*tmp)
		(*tmp)->next = new;
	*tmp = new;
	return (1);
}

/*
The function gets the tokens (free of quotes and already expanded)
into a linked list of cmd structs
*/
t_cmd	*get_cmds(t_token *token)
{
	t_token	*token_tmp;
	t_cmd	*cmd_tmp;
	t_cmd	*new;
	t_cmd	*cmd;

	token_tmp = token;
	new = NULL;
	cmd_tmp = NULL;
	cmd = NULL;
	while (token_tmp)
	{
		new = set_new_cmd(&token_tmp);
		if (!new)
			return (free_cmd(cmd), NULL);
		new->left = cmd_tmp;
		if (!cmd)
			cmd = new;
		if (cmd_tmp)
			cmd_tmp->next = new;
		cmd_tmp = new;
	}
	return (cmd);
}

t_cmd	*get_tree(t_cmd *cmd)
{
	t_cmd	*ret;

	if (cmd && cmd->next && cmd->next->type == PIPE)
	{
		ret = cmd->next;
		ret->left = cmd;
		ret->next = get_tree(ret->next);
		cmd->left = NULL;
		cmd->next = NULL;
	}
	else
	{
		ret = cmd;
		ret->left = NULL;
		ret->next = NULL;
	}
	return (ret);
}
