/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_quotes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pde-told <pde-told@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/10 14:24:02 by pde-told          #+#    #+#             */
/*   Updated: 2026/02/16 15:12:03 by pde-told         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
#include "parser.h"
#include "memory.h"
#include "execution.h"

/*
Takes token, returns head of new token chain (analyse quotes,
remove quotes, expansion).
*/
t_token	*split_quotes(t_token *token, t_data *data)
{
	t_token	*head;
	t_token	*tmp;

	head = get_tmp_token(token->content, token->left);
	tmp = head;
	if (!remove_quotes(&head))
		return (free_token(head), NULL);
	while (tmp)
	{
		if ((tmp->quoted == NONE || tmp->quoted == DOUBLE)
			&& !tmp->expanded && ft_strchr(tmp->content, '$'))
			tmp->content = expand_simple(tmp->content, data);
		tmp->expanded = 1;
		if (!tmp->content)
			return (free_token(head), NULL);
		if (tmp->quoted == NONE && !is_empty(tmp->content) && !split_token(tmp))
			return (free_token(head), NULL);
		tmp = tmp->next;
	}
	return (head);
}

t_token	*get_tmp_token(char *s, t_token *left)
{
	int		i;
	char	*elmt;
	t_token	*tmp;
	t_token	*token;

	i = 0;
	tmp = left;
	token = NULL;
	while (s[i])
	{
		elmt = get_tmp_elmt(s, &i);
		if (!elmt)
			return (free_token(token), NULL);
		if (!add_token_node(&token, elmt, &tmp))
			return (free(elmt), free_token(token), NULL);
		free(elmt);
	}
	return (token);
}

char	*get_tmp_elmt(char *s, int *i)
{
	int		j;
	char	*elmt;
	int		start;
	int		end;

	j = 0;
	start = *i;
	end = get_tmp_elmt_len(s, *i);
	elmt = ft_calloc((end - start + 2), 1);
	if (!elmt)
		return (NULL);
	while (start <= end)
		elmt[j++] = s[start++];
	elmt[j] = '\0';
	*i = end + 1;
	return (elmt);
}

int	get_tmp_elmt_len(char *s, int len)
{
	char	c;

	if (s[len] == '"' || s[len] == 39)
	{
		c = s[len++];
		while (s[len] && s[len] != c)
			len++;
		return (len);
	}
	else
	{
		while (s[len] && s[len] != '"' && s[len] != 39)
			len++;
		return (len - 1);
	}
}
